#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <ctime>

std::string get_time() {
    std::time_t now = std::time(nullptr);
    std::tm* t = std::localtime(&now);
    char buf[20];
    std::strftime(buf, sizeof(buf), "%d.%m.%Y %H:%M:%S", t);
    return std::string(buf);
}

void write_log(std::ofstream& log, const std::string& msg) {
    log << get_time() << " | " << msg << "\n";
}

bool cmp_asc(const std::string& a, const std::string& b) {
    if (a.size() != b.size()) {
        return a.size() < b.size();
    }
    return a < b;
}

bool cmp_desc(const std::string& a, const std::string& b) {
    if (a.size() != b.size()) {
        return a.size() > b.size();
    }
    return a < b;
}

int main() {
    std::ofstream log("log.txt");
    if (!log.is_open()) {
        std::cout << "Error: cannot open log.txt\n";
        return 1;
    }

    write_log(log, "opening file \"input.txt\"");
    std::ifstream in("input.txt");
    if (!in.is_open()) {
        write_log(log, "error: cannot open \"input.txt\"");
        write_log(log, "program has ended with code 1");
        std::cout << "Error: cannot open input.txt\n";
        return 1;
    }
    write_log(log, "file \"input.txt\" has been opened successfully");

    write_log(log, "opening file \"output.txt\"");
    std::ofstream out("output.txt");
    if (!out.is_open()) {
        write_log(log, "error: cannot open \"output.txt\"");
        write_log(log, "program has ended with code 1");
        std::cout << "Error: cannot open output.txt\n";
        return 1;
    }
    write_log(log, "file \"output.txt\" has been opened successfully");

    std::string delims;
    std::cout << "Enter delimiters: ";
    std::getline(std::cin, delims);
    write_log(log, "delimiters set to: \"" + delims + "\"");

    int order;
    std::cout << "Enter sort order (1 - ascending, 2 - descending): ";
    std::cin >> order;

    if (order != 1 && order != 2) {
        write_log(log, "error: invalid sort order");
        write_log(log, "program has ended with code 1");
        std::cout << "Error: invalid sort order\n";
        return 1;
    }
    if (order == 1) {
        write_log(log, "sort order: ascending");
    } else {
        write_log(log, "sort order: descending");
    }

    write_log(log, "reading lines from \"input.txt\"");
    std::string line;
    int line_count = 0;

    while (std::getline(in, line)) {
        line_count++;
        write_log(log, "got line: \"" + line + "\"");

        std::vector<std::string> words;
        std::string word;
        for (size_t i = 0; i < line.size(); i++) {
            char c = line[i];
            if (delims.find(c) != std::string::npos) {
                if (!word.empty()) {
                    words.push_back(word);
                    word.clear();
                }
            } else {
                word += c;
            }
        }
        if (!word.empty()) {
            words.push_back(word);
        }

        write_log(log, "sorting words in line");
        if (order == 1) {
            std::sort(words.begin(), words.end(), cmp_asc);
        } else {
            std::sort(words.begin(), words.end(), cmp_desc);
        }

        std::string result;
        for (size_t i = 0; i < words.size(); i++) {
            if (i > 0) {
                result += " ";
            }
            result += words[i];
        }

        out << result << "\n";
        write_log(log, "writing result to \"output.txt\": \"" + result + "\"");
    }

    if (line_count == 0) {
        write_log(log, "warning: \"input.txt\" is empty");
        std::cout << "Warning: input.txt is empty\n";
    }

    in.close();
    out.close();

    write_log(log, "program has ended with code 0");
    log.close();

    std::cout << "Done\n";
    return 0;
}
