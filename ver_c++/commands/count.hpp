#pragma once

#include <filesystem>
#include <fstream>
#include <string>
#include "nlohmann/json.hpp"

namespace fs = std::filesystem;
using json = nlohmann::json;

inline std::string count_words(const std::string& grade) {
    fs::path file = fs::path("/usr/words") / (grade + ".json");
    if (fs::exists(file)) {
        std::ifstream f(file);
        json data;
        f >> data;
        return std::to_string(data["words"].size());
    } else {
        return "なし";
    }
}
