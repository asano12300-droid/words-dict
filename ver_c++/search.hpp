#pragma once

#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include "nlohmann/json.hpp"

namespace fs = std::filesystem;
using json = nlohmann::json;

inline void search_word(const std::string& grade, const std::string& word) {
    fs::path file_url = fs::path("/usr/words") / (grade + ".json");
    if (fs::exists(file_url)) {
        std::ifstream f(file_url);
        json data;
        f >> data;
        auto& words = data["words"];
        if (words.contains(word)) {
            std::cout << word << ": " << words[word].get<std::string>() << "\n";
        } else {
            std::cout << word << "は登録されていません\n";
        }
    } else {
        std::cout << grade << ".jsonは存在しません。\n再度ご確認ください。\n";
    }
}
