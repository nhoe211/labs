// Лабораторная работа 1 — «Часы».
// Программа читает часы и минуты и печатает время словами с учётом падежей,
// например: «2 48» -> «2 часа 48 минут ночи».

#include <cctype>
#include <iostream>  // подключаем библиотеку ввода-вывода: std::cin, std::cout, std::endl

#ifdef _WIN32          // этот блок компилируется только под Windows
#define NOMINMAX       // чтобы windows.h не объявлял макросы min/max, которые мешают коду на C++
#include <windows.h>   // SetConsoleOutputCP, SetConsoleCP
#endif

// Анонимное пространство имён: всё внутри него видно только в этом файле (main.cpp).
// Здесь лежат константы (вместо «магических чисел»), перечисления и вспомогательные функции.
namespace {

    const int kMinHours = 0;     // наименьшее допустимое значение часов
    const int kMaxHours = 23;    // наибольшее допустимое значение часов
    const int kMinMinutes = 0;   // наименьшее допустимое значение минут
    const int kMaxMinutes = 59;  // наибольшее допустимое значение минут

    const int kNoonHour = 12;      // час, на который приходится полдень (12 00)
    const int kMidnightHour = 0;   // час, на который приходится полночь (00 00)
    const int kMorningStart = 5;   // утро начинается в 5 часов (5 <= утро < 12)
    const int kDayStart = 12;      // день начинается в 12 часов (12 < день < 18)
    const int kEveningStart = 18;  // вечер начинается в 18 часов (18 <= вечер <= 23)

    const int kHoursInHalfDay = 12;  // сколько часов в половине суток (для перевода 13 -> 1, 21 -> 9)

    const int kDecimalBase = 10;   // делитель, чтобы получить последнюю цифру числа (n % 10)
    const int kHundredBase = 100;  // делитель, чтобы получить две последние цифры числа (n % 100)
    const int kTeensStart = 11;    // числа 11..14 всегда идут с формой «часов / минут»
    const int kTeensEnd = 14;      // конец диапазона 11..14
    const int kOneDigit = 1;       // последняя цифра 1 -> «час / минута»
    const int kFewDigitStart = 2;  // последняя цифра 2..4 -> «часа / минуты»
    const int kFewDigitEnd = 4;    // конец диапазона 2..4

#ifdef _WIN32
    const int kConsoleCodePage = CP_UTF8;
#endif

    const int kSuccessExitCode = 0;  // код возврата программы, если всё прошло успешно
    const int kErrorExitCode = 1;    // код возврата программы, если введены неправильные данные

    // Часть суток. enum class — перечисление: переменная может принимать только одно из этих значений.
    enum class DayPart {
        Morning,  // утро
        Day,      // день
        Evening,  // вечер
        Night,    // ночь
    };

    // Форма слова после числа: 1 час / 2 часа / 5 часов (и так же для минут).
    enum class WordForm {
        One,   // форма для 1, 21, 31 ... («час», «минута»)
        Few,   // форма для 2-4, 22-24 ... («часа», «минуты»)
        Many,  // форма для 0, 5-20, 25-30 ... («часов», «минут»)
    };

    // Настраивает консоль так, чтобы русские буквы отображались правильно.
    // Clang записывает русские строковые литералы в UTF-8.
    void SetupConsole() {
#ifdef _WIN32
        SetConsoleOutputCP(kConsoleCodePage);  // вывод в консоль — в UTF-8
        SetConsoleCP(kConsoleCodePage);        // ввод с клавиатуры — тоже в UTF-8
#endif
    }

    // Считывает часы и минуты с клавиатуры. Возвращает true, если удалось прочитать два целых числа.
    // Параметры передаются по ссылке (&), чтобы функция могла записать в них прочитанные значения.
    bool ReadTime(int& hours, int& minutes) {
        std::cout << "Введите часы и минуты через пробел: ";  // выводим подсказку пользователю
        if (!(std::cin >> hours)) {
            return false;
        }
        const int separator = std::cin.peek();
        if (separator == std::char_traits<char>::eof() ||
            !std::isspace(static_cast<unsigned char>(separator)) ||
            !(std::cin >> minutes)) {
            return false;
        }

        for (int next = std::cin.peek(); next != std::char_traits<char>::eof() && next != '\n';
             next = std::cin.peek()) {
            if (!std::isspace(static_cast<unsigned char>(next))) {
                return false;
            }
            std::cin.get();
        }
        return true;
    }

    // Проверяет, что часы лежат в [0; 23], а минуты — в [0; 59].
    bool IsValidTime(int hours, int minutes) {
        const bool areHoursValid = hours >= kMinHours && hours <= kMaxHours;            // часы в допустимом диапазоне?
        const bool areMinutesValid = minutes >= kMinMinutes && minutes <= kMaxMinutes;  // минуты в допустимом диапазоне?
        return areHoursValid && areMinutesValid;  // время верное, только если верно и то, и другое
    }

    // Определяет часть суток по часу (вызывается, когда время — не ровно полдень и не ровно полночь).
    DayPart GetDayPart(int hours) {
        if (hours >= kMorningStart && hours < kDayStart) {  // 5..11 — утро
            return DayPart::Morning;
        }
        if (hours >= kDayStart && hours < kEveningStart) {  // 12..17 — день (12 часов сюда попадает только с минутами, например 12 23)
            return DayPart::Day;
        }
        if (hours >= kEveningStart) {  // 18..23 — вечер
            return DayPart::Evening;
        }
        return DayPart::Night;  // всё остальное (0..4) — ночь
    }

    // Переводит час из 24-часового формата в 12-часовой: 13 -> 1, 21 -> 9, 0 -> 12, 12 -> 12.
    int ConvertTo12HourFormat(int hours) {
        const int convertedHours = hours % kHoursInHalfDay;  // остаток от деления на 12: 13 -> 1, 12 -> 0, 0 -> 0
        if (convertedHours == 0) {                           // 0 и 12 часов дают остаток 0
            return kHoursInHalfDay;                          // в 12-часовом формате это «12»
        }
        return convertedHours;  // иначе остаток и есть нужный час
    }

    // Выбирает форму слова для числа по правилам русского языка.
    WordForm GetWordForm(int number) {
        const int lastTwoDigits = number % kHundredBase;                   // две последние цифры (для 11..14)
        if (lastTwoDigits >= kTeensStart && lastTwoDigits <= kTeensEnd) {  // 11, 12, 13, 14 -> «часов», «минут»
            return WordForm::Many;
        }

        const int lastDigit = number % kDecimalBase;  // последняя цифра числа
        if (lastDigit == kOneDigit) {                 // 1, 21, 31, 41, 51 -> «час», «минута»
            return WordForm::One;
        }
        if (lastDigit >= kFewDigitStart && lastDigit <= kFewDigitEnd) {  // 2-4, 22-24 ... -> «часа», «минуты»
            return WordForm::Few;
        }
        return WordForm::Many;  // все остальные числа -> «часов», «минут»
    }

    // Печатает слово «час» в нужной форме для числа hours.
    void PrintHoursWord(int hours) {
        switch (GetWordForm(hours)) {  // выбираем ветку по форме слова
        case WordForm::One:
            std::cout << "час";  // 1 час
            break;               // break — выходим из switch, чтобы не «провалиться» в следующий case
        case WordForm::Few:
            std::cout << "часа";  // 2 часа
            break;
        case WordForm::Many:
            std::cout << "часов";  // 5 часов
            break;
        }
    }

    // Печатает слово «минута» в нужной форме для числа minutes.
    void PrintMinutesWord(int minutes) {
        switch (GetWordForm(minutes)) {
        case WordForm::One:
            std::cout << "минута";  // 1 минута
            break;
        case WordForm::Few:
            std::cout << "минуты";  // 2 минуты
            break;
        case WordForm::Many:
            std::cout << "минут";  // 5 минут
            break;
        }
    }

    // Печатает часть суток в родительном падеже: «утра», «дня», «вечера», «ночи».
    void PrintDayPart(DayPart dayPart) {
        switch (dayPart) {
        case DayPart::Morning:
            std::cout << "утра";
            break;
        case DayPart::Day:
            std::cout << "дня";
            break;
        case DayPart::Evening:
            std::cout << "вечера";
            break;
        case DayPart::Night:
            std::cout << "ночи";
            break;
        }
    }

    // Печатает время словами. Время уже проверено функцией IsValidTime.
    void PrintTime(int hours, int minutes) {
        if (hours == kNoonHour && minutes == 0) {  // 12 00 — особый случай
            std::cout << "полдень";
            return;  // return — выходим из функции, дальше печатать ничего не нужно
        }
        if (hours == kMidnightHour && minutes == 0) {  // 00 00 — особый случай
            std::cout << "полночь";
            return;
        }

        const DayPart dayPart = GetDayPart(hours);              // часть суток считаем по исходному (24-часовому) часу
        const int displayHours = ConvertTo12HourFormat(hours);  // час, который будем печатать (13 -> 1)

        std::cout << displayHours << ' ';  // печатаем число часов и пробел
        PrintHoursWord(displayHours);      // «час» / «часа» / «часов» — по печатаемому числу, а не по исходному

        if (minutes != 0) {                      // минуты печатаем, только если они не нулевые
            std::cout << ' ' << minutes << ' ';  // пробел, число минут, пробел
            PrintMinutesWord(minutes);           // «минута» / «минуты» / «минут»
        }

        std::cout << ' ';       // пробел перед частью суток
        PrintDayPart(dayPart);  // «утра» / «дня» / «вечера» / «ночи»

        if (minutes == 0) {         // если минут нет — время «ровное»
            std::cout << " ровно";  // 5 часов утра ровно
        }
    }

}  // namespace

// Точка входа в программу. Здесь только «управление»: настроить консоль, прочитать, проверить, напечатать.
int main(int, char**) {
    SetupConsole();  // включаем русский язык в консоли (делаем это до любого вывода)

    int hours = 0;    // сюда будут прочитаны часы
    int minutes = 0;  // сюда будут прочитаны минуты

    if (!ReadTime(hours, minutes) || !IsValidTime(hours, minutes)) {  // ввод не удался ИЛИ время вне диапазона
        std::cout << "Введены недопустимые данные" << std::endl;      // сообщение об ошибке
        return kErrorExitCode;                                        // завершаем программу с кодом ошибки
    }

    PrintTime(hours, minutes);  // печатаем время словами
    std::cout << std::endl;     // переводим строку в конце вывода

    return kSuccessExitCode;  // программа завершилась успешно
}
