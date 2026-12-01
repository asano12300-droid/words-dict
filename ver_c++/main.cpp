#include <exception>
#include <filesystem>
#include <iostream>
#include <string>

#include "commands/add.hpp"
#include "commands/count.hpp"
#include "commands/help.hpp"
#include "commands/list.hpp"
#include "commands/search.hpp"

namespace fs = std::filesystem;

void ensure_data_dir() {
    fs::path dir = "/usr/words";
    if (!fs::exists(dir)) {
        std::error_code ec;
        if (!fs::create_directories(dir, ec)) {
            std::cerr << "エラー: /usr/words の作成に失敗しました (" << ec.message() << ")\n"
                      << "初回のみ `sudo mkdir -p /usr/words && sudo chmod 777 /usr/words` を実行するか、`sudo words` で実行してください。\n";
            throw std::runtime_error("Permission denied");
        }
    }
}

void command(int argc, char* argv[]) {
    ensure_data_dir();

    if (argc < 3) {
        std::string grade;
        std::cout << "何級ですか？ :ex)２級 -> 2q(半角): ";
        if (!std::getline(std::cin, grade)) throw std::runtime_error("EOF");

        std::string amount_words = count_words(grade);
        std::string select;
        std::cout << grade << ": " << amount_words << " 件 \n"
                  << "1.追加 2.検索 3.一覧 \n"
                  << "何をしますか？: ";
        if (!std::getline(std::cin, select)) throw std::runtime_error("EOF");

        if (select == "1") {
            add_command(grade);
        } else if (select == "2") {
            std::string word;
            std::cout << "検索したい単語: ";
            if (!std::getline(std::cin, word)) throw std::runtime_error("EOF");
            search_word(grade, word);
        } else if (select == "3") {
            list_words(grade);
        } else {
            std::cout << "無効な操作です。\n";
        }
    } else {
        std::string opt = argv[1];
        std::string grade = argv[2];

        if (opt == "-d") {
            if (grade.empty()) {
                std::cout << "何級か選択してください\n";
            } else {
                list_words(grade);
            }
        } else if (opt == "-a") {
            if (grade.empty()) {
                std::cout << "何級か選択してください\n";
            } else {
                add_command(grade);
            }
        } else if (opt == "-s") {
            if (grade.empty()) {
                std::cout << "何級か選択してください\n";
            } else if (argc < 4 || std::string(argv[3]).empty()) {
                std::cout << "検索したい単語を指定してください\n";
            } else {
                search_word(grade, argv[3]);
            }
        } else if (opt == "-h") {
            show_help();
        } else {
            show_help();
        }
    }
}

int main(int argc, char* argv[]) {
    try {
        command(argc, argv);
    } catch (...) {
        std::cout << "終了します\n";
    }
    return 0;
}
