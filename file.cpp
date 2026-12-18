#include "file.h"
#include <fstream>
#include <sstream>
#include <windows.h>
#include <filesystem>
using namespace std;

int countWords(const wstring& name) {
    ifstream file{filesystem::path(name)};
    if (!file) throw wstring(L"Не удалось открыть файл.");
    string line;
    int count = 0;
    while (getline(file, line)) {
        int n = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS,
                                    line.c_str(), -1, nullptr, 0);
        if (!n) throw wstring(L"Нужен текст в кодировке UTF-8.");
        wstring text(n, L' ');
        MultiByteToWideChar(CP_UTF8, 0, line.c_str(), -1, text.data(), n);
        for (auto& c : text)
            if (!iswalpha(c)) c = L' ';
        wistringstream words(text);
        wstring word;
        while (words >> word)
            if (word.size() <= 4) ++count;
    }
    if (file.bad()) throw wstring(L"Ошибка чтения файла.");
    return count;
}
