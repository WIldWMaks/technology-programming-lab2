#include "train.h"
#include "file.h"
#include <fcntl.h>
#include <io.h>
#include <clocale>
using namespace std;

int input(const wchar_t* prompt, int low, int high) {
    wcout << prompt;
    wstring s;
    getline(wcin, s);
    if (s.empty() || s.find_first_not_of(L"0123456789") != wstring::npos)
        throw wstring(L"Введите целое число.");
    int n = stoi(s);
    if (n < low || n > high) throw wstring(L"Нет такого пункта или позиции.");
    return n;
}

wstring key(wstring city) {
    for (auto& c : city) {
        c = towlower(c);
        if (c == L'ё') c = L'ж';
        else if (c >= L'ж' && c <= L'я') ++c;
    }
    return city;
}

void sortTrains(TRAIN** a, int n) {
    for (int i = 1; i < n; ++i) {
        int j = i;
        while (j > 0 && key(a[j]->getCity()) < key(a[j-1]->getCity())) {
            swap(a[j], a[j-1]);
            --j;
        }
    }
}

void add(TRAIN**& a, int& n) {
    wcout << L"Доступные позиции: 1.." << n+1 << '\n';
    int pos = input(L"Куда вставить: ", 1, n+1) - 1;
    TRAIN* train = new TRAIN;
    TRAIN** next;
    try {
        wcin >> *train;
        next = new TRAIN*[n+1];
    } catch (...) {
        delete train;
        throw;
    }
    for (int i = 0; i < pos; ++i) next[i] = a[i];
    next[pos] = train;
    for (int i = pos; i < n; ++i) next[i+1] = a[i];
    delete[] a;
    a = next;
    ++n;
    sortTrains(a, n);
    wcout << L"Добавлено: " << *train << '\n';
}

void show(TRAIN** a, int n, int after) {
    bool found = false;
    for (int i = 0; i < n; ++i) {
        if (a[i]->getMinutes() > after) {
            wcout << i+1 << L". " << *a[i] << '\n';
            found = true;
        }
    }
    if (!found) wcout << L"Поездов нет.\n";
}

int main() {
    setlocale(LC_ALL, "Russian");
    _setmode(_fileno(stdin), _O_U16TEXT);
    _setmode(_fileno(stdout), _O_U16TEXT);
    TRAIN** a = nullptr;
    int n = 0;
    while (wcin) {
        try {
            wcout << L"\n1. Добавить   2. Изменить   3. Удалить\n"
                  << L"4. Расписание   5. Поезда после времени\n"
                  << L"6. Слова до 4 букв   0. Выход\n";
            int cmd = input(L"Выбор: ", 0, 6);
            if (cmd == 0) break;
            if (cmd == 1) add(a, n);
            if (cmd == 2 || cmd == 3) {
                show(a, n, -1);
                if (!n) continue;
                int i = input(L"Позиция: ", 1, n) - 1;
                if (cmd == 2) {
                    wcin >> *a[i];
                    wcout << L"Изменено: " << *a[i] << '\n';
                    sortTrains(a, n);
                } else {
                    delete a[i];
                    for (int j = i; j < n-1; ++j) a[j] = a[j+1];
                    --n;
                    wcout << L"Запись удалена.\n";
                }
            }
            if (cmd == 4) show(a, n, -1);
            if (cmd == 5) {
                wcout << L"Позже (ЧЧ:ММ): ";
                show(a, n, readTime(wcin));
            }
            if (cmd == 6) {
                wcout << L"Имя файла: ";
                wstring name;
                getline(wcin, name);
                int count = countWords(name);
                wcout << L"Слов длиной до 4 букв: " << count << '\n';
            }
        } catch (const wstring& error) {
            if (wcin) wcout << L"Ошибка: " << error << '\n';
        } catch (const out_of_range&) {
            wcout << L"Слишком большое число.\n";
        } catch (const bad_alloc&) {
            wcout << L"Недостаточно памяти.\n";
            break;
        }
    }
    for (int i = 0; i < n; ++i) delete a[i];
    delete[] a;
}
