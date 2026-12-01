# words/Scripts/Commands/add.py

import os
import json
import datetime
from pathlib import Path
from . import grades

directory = Path(__file__).resolve().parents[2] / "Datas"

def create_words(grade: str):
    os.makedirs(directory, exist_ok=True)
    today = datetime.datetime.now()
    creatingDate = today.strftime("%Y/%m/%d %H:%M:%S")

    file_url = f"{directory}/{grade}.json"
    if grade == "1q":
        data = grades.grade_1()
    elif grade == "pre1q":
        data = grades.grade_pre1()
    elif grade == "2q":
        data = grades.grade_2()
    elif grade == "pre2q":
        data = grades.grade_pre2()
    elif grade == "all":
        words1 = grades.grade_1()['words']
        words2 = grades.grade_pre1()['words']
        words3 = grades.grade_2()['words']
        words4 = grades.grade_pre2()['words']

        # 重複を排除してすべての級の単語を統合（後の辞書が優先される）
        merged_words = words4 | words3 | words2 | words1

        data = {
            "creatingDate": creatingDate,
            "updatingDate": creatingDate,
            "words": merged_words
        }
    else:
        return

    with open(file_url, "w", encoding="utf-8") as f:
        json.dump(data, f, ensure_ascii=False, indent=2)

def add_words(grade: str, new_word: str, new_meaning: str):
    file_url = f"{directory}/{grade}.json"
    with open(file_url, "r", encoding="utf-8") as f:
        data = json.load(f)
        
    today = datetime.datetime.now()
    now = today.strftime("%Y/%m/%d %H:%M:%S")

    data['words'][new_word] = new_meaning
    data['updatingDate'] = now

    with open(file_url, "w", encoding="utf-8") as f:
        json.dump(data, f, ensure_ascii=False, indent=2)
    print(f"「{new_word}: {new_meaning}」を {grade} に追加しました。")

def add(grade):
    file_url = f"{directory}/{grade}.json"  
    if not os.path.exists(file_url):
        create_words(grade)
    else:
        new_word = input("追加したい英単語を入力: ")
        new_meaning = input("その意味: ")
        add_words(grade, new_word, new_meaning)