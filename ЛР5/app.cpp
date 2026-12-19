#include "app.hpp"

#include <array>
#include <bitset>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <stdexcept>
#include <string>
#include <vector>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace lab {
namespace {
enum class Nav : char {
    next = 'n',
    previous = 'p',
    exit = 'q'
};
constexpr int alphabet = 128;

[[nodiscard]] bool samePath(const std::filesystem::path& a, const std::filesystem::path& b) {
#ifdef _WIN32
    if (CompareStringOrdinal(a.c_str(), -1, b.c_str(), -1, TRUE) == CSTR_EQUAL)
        return true;
#else
    if (a == b)
        return true;
#endif
    return std::filesystem::exists(a) && std::filesystem::exists(b) && std::filesystem::equivalent(a, b);
}

std::string read(const char* path) {
    std::ifstream in(path, std::ios::binary);
    if (!in)
        throw std::runtime_error("Cannot open input");
    std::string bytes{std::istreambuf_iterator<char>(in), {}};
    for (const unsigned char c : bytes)
        if (c >= alphabet)
            throw std::runtime_error("Input must be ASCII");
    return bytes;
}

void write(const char* path, const std::string& data) {
    std::ofstream out(path, std::ios::binary | std::ios::trunc);
    out.write(data.data(), static_cast<std::streamsize>(data.size()));
    out.close();
    if (!out)
        throw std::runtime_error("Cannot write output");
}

std::vector<int> shifts(const std::string& book) {
    std::vector<int> key;
    int sum = 0;
    bool inside = false;
    for (const unsigned char c : book) {
        const bool letter = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
        if (letter || (c >= '0' && c <= '9')) {
            sum = (sum + c) % alphabet;
            inside = true;
        } else if (inside) {
            key.push_back(sum);
            inside = false;
            sum = 0;
        }
    }
    if (inside)
        key.push_back(sum);
    if (key.empty())
        throw std::runtime_error("Codebook has no words");
    return key;
}

std::string transform(std::string bytes, const std::vector<int>& key, int direction) {
    for (std::size_t i = 0; i < bytes.size(); ++i)
        bytes[i] = static_cast<char>((bytes[i] + direction * key[i % key.size()] + alphabet) % alphabet);
    return bytes;
}

void menu() {
    std::cout << "n Next  p Previous  q Quit: ";
}
void statistics(const std::string& input, const std::string& coded, std::size_t words) {
    std::array<std::size_t, alphabet> count{};
    std::array<std::bitset<alphabet>, alphabet> variants{};
    for (std::size_t i = 0; i < input.size(); ++i) {
        const auto c = static_cast<unsigned char>(input[i]);
        ++count[c];
        variants[c].set(static_cast<unsigned char>(coded[i]));
    }
    std::vector<int> codes;
    for (int c = 0; c < alphabet; ++c)
        if (count[c])
            codes.push_back(c);
    std::cout << "Words: " << words << ", input bytes: " << input.size() << '\n';
    constexpr std::size_t page = 5;
    std::size_t start = 0;
    do {
        std::cout << "Symbol  ASCII      Count  Variants\n";
        for (std::size_t i = start; i < codes.size() && i < start + page; ++i) {
            const int c = codes[i];
            const std::string symbol = c > 32 && c < 127 ? std::string(1, static_cast<char>(c)) : ".";
            std::cout << std::setw(6) << symbol << std::setw(7) << c << std::setw(11) << count[c] << std::setw(10) << variants[c].count() << '\n';
        }
        char command = 0;
        menu();
        if (!(std::cin >> command))
            return;
        switch (static_cast<Nav>(command)) {
            case Nav::next:
                if (start + page < codes.size())
                    start += page;
                break;
            case Nav::previous:
                if (start >= page)
                    start -= page;
                break;
            case Nav::exit:
                return;
            default:
                std::cout << "Unknown command\n";
        }
    } while (true);
}
}  // namespace
int run(int argc, char** argv) {
    if (argc != 5) {
        std::cerr << "Usage: lab05 text book encoded decoded\n";
        return 1;
    }
    try {
        for (int i = 1; i < 5; ++i)
            for (int j = i + 1; j < 5; ++j) {
                const auto a = std::filesystem::weakly_canonical(std::filesystem::absolute(argv[i])).make_preferred();
                const auto b = std::filesystem::weakly_canonical(std::filesystem::absolute(argv[j])).make_preferred();
                if (samePath(a, b))
                    throw std::runtime_error("Use four different files");
            }
        const auto original = read(argv[1]);
        const auto key = shifts(read(argv[2]));
        write(argv[3], transform(original, key, 1));
        const auto coded = read(argv[3]);
        write(argv[4], transform(coded, key, -1));
        statistics(original, coded, key.size());
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
    return 0;
}
}  // namespace lab
