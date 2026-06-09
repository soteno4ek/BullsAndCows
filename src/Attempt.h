#pragma once
#include <string>

struct Attempt {
    std::string guess;
    int bulls;
    int cows;
    
    Attempt(std::string g, int b, int c);
};