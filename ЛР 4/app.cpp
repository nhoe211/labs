#include "app.hpp"
#include <algorithm>
#include <array>
#include <iomanip>
#include <iostream>
#include <random>
#include <vector>

namespace lab {
namespace {
enum class Choice { exit, fixed, dynamic };
struct Counts { long long comparisons=0, swaps=0; };
bool before(int a,int b,bool ascending) { return ascending ? a<b : a>b; }

Counts selection(int* a,int n,bool ascending)
{
    Counts result;
    for(int i=0;i<n-1;++i) {
        int best=i;
        for(int j=i+1;j<n;++j) {
            ++result.comparisons;
            if(before(a[j],a[best],ascending)) best=j;
        }
        if(best!=i) {
            std::swap(a[i],a[best]);
            ++result.swaps;
        }
    }
    return result;
}

Counts bubble(int* a,int n,bool ascending)
{
    Counts result;
    for(int end=n;end>1;--end) {
        bool changed=false;
        for(int j=1;j<end;++j) {
            ++result.comparisons;
            if(before(a[j],a[j-1],ascending)) {
                std::swap(a[j],a[j-1]);
                ++result.swaps;
                changed=true;
            }
        }
        if(!changed) break;
    }
    return result;
}

template<class Array> void show(const Array& a)
{
    for(const int v:a) std::cout << std::setw(4) << v;
    std::cout << '\n';
}

template<class Array> void compare(Array& input,bool ascending,bool print)
{
    auto other=input;
    const auto a=selection(input.data(),static_cast<int>(input.size()),ascending);
    const auto b=bubble(other.data(),static_cast<int>(other.size()),ascending);
    std::cout << std::left << std::setw(14) << "Method" << std::right
              << std::setw(14) << "Comparisons" << std::setw(10) << "Swaps" << '\n';
    std::cout << std::left << std::setw(14) << "Selection" << std::right
              << std::setw(14) << a.comparisons << std::setw(10) << a.swaps << '\n';
    std::cout << std::left << std::setw(14) << "Bubble" << std::right
              << std::setw(14) << b.comparisons << std::setw(10) << b.swaps << '\n';
    if(print) { show(input); show(other); }
    std::cout << (other==input ? "Results agree\n" : "Results differ\n");
}

void menu() { std::cout << "1 Fixed   2 Dynamic   0 Exit: "; }
}
int run()
{
    std::mt19937 engine(std::random_device{}());
    std::uniform_int_distribution<int> value(0,99);
    int command=0;
    while(menu(),std::cin>>command) {
        switch(static_cast<Choice>(command)) {
            case Choice::exit: return 0;
            case Choice::fixed: {
                std::array<int,8> a{};
                for(auto& x:a) x=value(engine);
                show(a);
                compare(a,true,true);
                compare(a,true,true);
                compare(a,false,true);
                break;
            }
            case Choice::dynamic: {
                int n=0;
                std::cout << "Size (1..20000): ";
                if(!(std::cin>>n)) return 1;
                if(n<1||n>20000) { std::cout << "Invalid size\n"; break; }
                std::vector<int> a(n);
                for(auto& x:a) x=value(engine);
                compare(a,true,false);
                break;
            }
            default: std::cout << "Unknown command\n";
        }
    }
    return 0;
}
}
