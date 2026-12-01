#pragma once

#include <iostream>

inline void show_help() {
    std::cout << "words ヘルプメニュー\n"
              << "-a: 単語追加\n"
              << "-d: 単語一覧\n"
              << "-s: 単語検索\n"
              << "-h: ヘルプ\n";
}
