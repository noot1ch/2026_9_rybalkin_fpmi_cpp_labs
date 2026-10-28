//Разбить строку на слова и отсортировать их по длине (по возрастанию/убыванию — решает пользователь). Если длина слов совпадает, отсортировать их в лексикографическом порядке.

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

int main() {
    std::string delimeters = " ,./\\]['\"!?";

    std::cout << "Enter your string:" << std::endl;
    std::string s, order;
    std::getline(std::cin, s);
    std::cout << "encrease (enc) / decrease (dec)" << std::endl;
    std::cin >> order;

    std::vector<std::string> words;
    std::string current_word;

    for (char c : s) {
        if (delimeters.find(c) != std::string::npos) {
            if (!current_word.empty()) {
                words.push_back(current_word);
                current_word = "";
            }
        } else {
            current_word += c;
        }
    }
    if (!current_word.empty()) words.push_back(current_word);

    if (order == "enc")
        std::sort(words.begin(), words.end(), [](std::string& a, std::string& b) {
            if (a.size() != b.size()) return a.size() < b.size();
            return a < b;
        });
    else
        std::sort(words.begin(), words.end(), [](std::string& a, std::string& b) {
            if (a.size() != b.size()) return a.size() > b.size();
            return a < b;
        });

    for (std::string& x : words) {
        std::cout << x << " ";
    }
    std::cout << std::endl;
    
    return 0;
}
