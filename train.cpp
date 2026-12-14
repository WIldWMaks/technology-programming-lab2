#include "train.h"
#include <iomanip>
#include <stdexcept>
using namespace std;

TRAIN::TRAIN() : number(0), minutes(0) {
    wcout << L"TRAIN: конструктор без параметров (новая запись)\n";
}

TRAIN::TRAIN(const wstring& place, int n, int time) {
    setCity(place);
    setNumber(n);
    setMinutes(time);
    wcout << L"TRAIN: конструктор с параметрами, поезд " << number << '\n';
}

TRAIN::TRAIN(const TRAIN& other)
    : city(other.city), number(other.number), minutes(other.minutes) {
    wcout << L"TRAIN: копирование поезда " << number << '\n';
}

TRAIN::~TRAIN() {
    wcout << L"TRAIN: деструктор, поезд " << number << '\n';
}

const wstring& TRAIN::getCity() const { return city; }
int TRAIN::getNumber() const { return number; }
int TRAIN::getMinutes() const { return minutes; }

void TRAIN::setCity(const wstring& place) {
    auto start = place.find_first_not_of(L" \t");
    if (start == wstring::npos) throw wstring(L"Введите пункт назначения.");
    city = place.substr(start, place.find_last_not_of(L" \t") - start + 1);
}

void TRAIN::setNumber(int n) {
    if (n <= 0) throw wstring(L"Номер должен быть целым и положительным.");
    number = n;
}

void TRAIN::setMinutes(int time) {
    if (time < 0 || time >= 1440) throw wstring(L"Введите время от 00:00 до 23:59.");
    minutes = time;
}

int readTime(wistream& in) {
    wstring s;
    getline(in, s);
    if (s.size() != 5 || s[2] != L':' ||
        s.substr(0, 2).find_first_not_of(L"0123456789") != wstring::npos ||
        s.find_first_not_of(L"0123456789", 3) != wstring::npos)
        throw wstring(L"Введите время от 00:00 до 23:59.");
    int h = stoi(s.substr(0, 2)), m = stoi(s.substr(3));
    if (h > 23 || m > 59) throw wstring(L"Введите время от 00:00 до 23:59.");
    return h * 60 + m;
}

wistream& operator>>(wistream& in, TRAIN& train) {
    wstring place, s;
    wcout << L"Пункт назначения: ";
    getline(in, place);
    wcout << L"Номер поезда: ";
    getline(in, s);
    if (s.empty() || s.find_first_not_of(L"0123456789") != wstring::npos)
        throw wstring(L"Номер должен быть целым и положительным.");
    int n = stoi(s);
    wcout << L"Время (ЧЧ:ММ): ";
    int time = readTime(in);
    if (n <= 0) throw wstring(L"Номер должен быть целым и положительным.");
    train.setCity(place);
    train.setNumber(n);
    train.setMinutes(time);
    return in;
}

wostream& operator<<(wostream& out, const TRAIN& train) {
    int t = train.getMinutes();
    out << train.getCity() << L", поезд " << train.getNumber() << L", "
        << setfill(L'0') << setw(2) << t / 60 << L':' << setw(2) << t % 60;
    out.fill(L' ');
    return out;
}
