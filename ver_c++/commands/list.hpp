#pragma once

#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include "nlohmann/json.hpp"

namespace fs = std::filesystem;
using json = nlohmann::json;

inline void list_words(const std::string& grade) {
    fs::path file_url = fs::path("/usr/words") / (grade + ".json");
    if (fs::exists(file_url)) {
        std::ifstream f(file_url);
        json data;
        f >> data;
        std::cout << "------単語一覧(最終更新: " << data["updatingDate"].get<std::string>() << ")------\n";
        int i = 1;
        for (const auto& [word, meaning] : data["words"].items()) {
            std::cout << i << ". " << word << ": " << meaning.get<std::string>() << "\n";
            i++;
        }
    } else {
        std::cout << grade << "の単語が登録されていません\n";
    }
}
