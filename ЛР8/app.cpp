#include "app.hpp"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

namespace lab {
namespace {
enum class Choice {
    exit,
    view,
    add,
    remove,
    english,
    russian,
    save
};
struct Dictionary {
    std::string engl, rus;
};
using Entries = std::vector<Dictionary>;

auto locate(Entries& words, const std::string& value) {
    return std::lower_bound(words.begin(), words.end(), value,
                            [](const Dictionary& item, const std::string& key) {
                                return item.engl < key;
                            });
}

bool load(Entries& words) {
    std::ifstream input("dictionary.txt");
    if (!input)
        return !std::filesystem::exists("dictionary.txt");
    Dictionary item;
    while (std::getline(input, item.engl)) {
        if (item.engl.empty() || !std::getline(input, item.rus) ||
            item.rus.empty())
            return false;
        auto at = locate(words, item.engl);
        if (at != words.end() && at->engl == item.engl)
            return false;
        words.insert(at, item);
    }
    return input.eof();
}

bool save(const Entries& words) {
    std::ofstream out("dictionary.txt", std::ios::trunc);
    for (const auto& item : words)
        out << item.engl << '\n' << item.rus << '\n';
    out.close();
    return bool(out);
}

void menu() {
    std::cout << "1 View  2 Add  3 Delete  4 EN-RU  5 RU-EN  6 Save  0 Exit: ";
}
}  // namespace
int run() {
    Entries words;
    if (!load(words)) {
        std::cerr << "Invalid dictionary file\n";
        return 1;
    }
    int command = 0;
    while (menu(), std::cin >> command) {
        const auto choice = static_cast<Choice>(command);
        switch (choice) {
            case Choice::exit:
                return 0;
            case Choice::view:
                for (const auto& item : words)
                    std::cout << item.engl << " = " << item.rus << '\n';
                break;
            case Choice::save:
                std::cout << (save(words) ? "Saved\n" : "Save failed\n");
                break;
            case Choice::add:
            case Choice::remove:
            case Choice::english: {
                std::string key, russian;
                std::cout << (choice == Choice::add
                                  ? "English and Russian (Latin): "
                                  : "English: ");
                if (!(std::cin >> key) ||
                    (choice == Choice::add && !(std::cin >> russian)))
                    return 1;
                const auto at = locate(words, key);
                const bool found = at != words.end() && at->engl == key;
                if (choice == Choice::add) {
                    if (found)
                        std::cout << "Already exists\n";
                    else
                        words.insert(at, {key, russian});
                } else if (!found)
                    std::cout << "Not found\n";
                else if (choice == Choice::remove)
                    words.erase(at);
                else
                    std::cout << at->rus << '\n';
                break;
            }
            case Choice::russian: {
                std::string key;
                std::cout << "Russian (Latin): ";
                if (!(std::cin >> key))
                    return 1;
                bool found = false;
                for (const auto& item : words)
                    if (item.rus == key) {
                        std::cout << item.engl << '\n';
                        found = true;
                    }
                if (!found)
                    std::cout << "Not found\n";
                break;
            }
            default:
                std::cout << "Unknown command\n";
        }
    }
    return 0;
}
}  // namespace lab
