#pragma once

#include <chrono>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include "nlohmann/json.hpp"

#ifndef WORD_DATA_DEFINED
#define WORD_DATA_DEFINED
struct WordData {
    std::string creatingDate;
    std::string updatingDate;
    std::unordered_map<std::string, std::string> words;
};
#endif

WordData grade_1();
WordData grade_pre1();
WordData grade_2();
WordData grade_pre2();

namespace fs = std::filesystem;
using json = nlohmann::json;

inline const fs::path DATA_DIR = "/usr/words";

inline std::string get_current_datetime() {
    auto now = std::chrono::system_clock::now();
    std::time_t now_c = std::chrono::system_clock::to_time_t(now);
    std::tm tm_now{};
#if defined(_WIN32)
    localtime_s(&tm_now, &now_c);
#else
    localtime_r(&now_c, &tm_now);
#endif
    std::ostringstream oss;
    oss << std::put_time(&tm_now, "%Y/%m/%d %H:%M:%S");
    return oss.str();
}

inline void create_words(const std::string& grade) {
    fs::create_directories(DATA_DIR);
    std::string creatingDate = get_current_datetime();

    fs::path file_url = DATA_DIR / (grade + ".json");
    WordData data;

    if (grade == "1q") {
        data = grade_1();
    } else if (grade == "pre1q") {
        data = grade_pre1();
    } else if (grade == "2q") {
        data = grade_2();
    } else if (grade == "pre2q") {
        data = grade_pre2();
    } else if (grade == "all") {
        auto words1 = grade_1().words;
        auto words2 = grade_pre1().words;
        auto words3 = grade_2().words;
        auto words4 = grade_pre2().words;

        std::unordered_map<std::string, std::string> merged_words = words4;
        for (const auto& [k, v] : words3) merged_words[k] = v;
        for (const auto& [k, v] : words2) merged_words[k] = v;
        for (const auto& [k, v] : words1) merged_words[k] = v;

        data = WordData{creatingDate, creatingDate, merged_words};
    } else {
        return;
    }

    json j;
    j["creatingDate"] = data.creatingDate;
    j["updatingDate"] = data.updatingDate;
    j["words"] = data.words;

    std::ofstream f(file_url);
    f << j.dump(2) << std::endl;
}

inline void add_words(const std::string& grade, const std::string& new_word, const std::string& new_meaning) {
    fs::path file_url = DATA_DIR / (grade + ".json");
    std::ifstream in_f(file_url);
    json data;
    in_f >> data;
    in_f.close();

    std::string now = get_current_datetime();
    data["words"][new_word] = new_meaning;
    data["updatingDate"] = now;

    std::ofstream out_f(file_url);
    out_f << data.dump(2) << std::endl;
    std::cout << "「" << new_word << ": " << new_meaning << "」を " << grade << " に追加しました。\n";
}

inline void add_command(const std::string& grade) {
    fs::path file_url = DATA_DIR / (grade + ".json");
    if (!fs::exists(file_url)) {
        create_words(grade);
    } else {
        std::string new_word, new_meaning;
        std::cout << "追加したい英単語を入力: ";
        std::getline(std::cin, new_word);
        std::cout << "その意味: ";
        std::getline(std::cin, new_meaning);
        add_words(grade, new_word, new_meaning);
    }
}
