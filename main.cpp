#include <iostream>
#include <vector>
#include <deque>
#include <list>
#include <set>
#include <map>
#include <algorithm>
#include <iterator>
#include <fstream>
#include <string>
#include <numeric>
#include <limits>
#include <cctype>

using namespace std;

int getInt(const string& prompt) {
    int x = 0;
    while (true) {
        cout << prompt;
        if (cin >> x) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return x;
        }
        cout << "  Ой! Похоже, это не целое число. Попробуйте ещё раз.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

bool isEnglishLetter(char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

string getWord(const string& prompt) {
    while (true) {
        cout << prompt;
        string s;
        if (!(cin >> s)) {
            cout << "  Ой! Не удалось прочитать слово. Попробуйте ещё раз.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        if (s.empty()) {
            cout << "  Ой! Слово не может быть пустым.\n";
            continue;
        }
        bool ok = true;
        for (char c : s) {
            if (!isEnglishLetter(c)) {
                ok = false;
                break;
            }
        }
        if (!ok) {
            cout << "  Ой! Слово должно состоять только из английских букв (без цифр, пробелов и символов).\n";
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return s;
    }
}

void task1() {
    cout << "\n=== Задание 1.1 ===\n";
    cout << "Мы прочитаем числа из текстового файла и выведем их на экран\n";
    cout << "в том же порядке, в котором они записаны в файле.\n\n";

    string filename = " ";
    cout << "Введите имя файла (например, numbers.txt): ";
    getline(cin, filename);
    if (filename.empty()) {
        cout << "  Ой! Имя файла не может быть пустым. Возвращаемся в меню.\n";
        return;
    }

    ifstream fin(filename);
    if (!fin.is_open()) {
        cout << "  Хм, файл '" << filename << "' не найден.\n";
        int choice = getInt("  Создать файл с тестовыми числами (10 20 30 40 50)? (1 - да, 0 - нет): ");
        if (choice == 1) {
            ofstream fout(filename);
            fout << "10 20 30 40 50";
            fout.close();
            fin.open(filename);
            if (!fin.is_open()) {
                cout << "  Не удалось создать файл. Возвращаемся в меню.\n";
                return;
            }
            cout << "  Готово! Файл создан.\n";
        } else {
            cout << "  Хорошо, возвращаемся в меню.\n";
            return;
        }
    }

    vector<int> V((istream_iterator<int>(fin)), istream_iterator<int>());
    fin.close();

    if (V.empty()) {
        cout << "  В файле не оказалось чисел. Возвращаемся в меню.\n";
        return;
    }

    cout << "\nПрочитанные числа: ";
    copy(V.begin(), V.end(), ostream_iterator<int>(cout, " "));
    cout << "\n";
}

void task2() {
    cout << "\n=== Задание 2.8 ===\n";
    cout << "Создадим дек (двустороннюю очередь) из N целых чисел.\n";
    cout << "Затем перед каждым элементом из ПЕРВОЙ половины дека\n";
    cout << "мы вставим число -1.\n\n";

    int N = 0;
    do {
        N = getInt("Введите чётный размер дека N (например, 6): ");
        if (N <= 0) cout << "  Ой! Размер должен быть больше нуля.\n";
        else if (N % 2 != 0) cout << "  Ой! Размер должен быть чётным (ведь мы будем делить его пополам).\n";
    } while (N <= 0 || N % 2 != 0);

    deque<int> D;
    cout << "\nТеперь введите " << N << " целых чисел — они станут элементами дека:\n";
    for (int i = 0; i < N; ++i) {
        int x = getInt("  Элемент " + to_string(i + 1) + ": ");
        D.push_back(x);
    }

    cout << "\nИсходный дек: ";
    for (auto it = D.begin(); it != D.end(); ++it) cout << *it << " ";
    cout << "\n";

    auto it = D.begin() + N / 2;
    for (int i = 0; i < N / 2; ++i) {
        --it;
        it = D.insert(it, -1);
    }

    cout << "\nГотово! Дек после вставки -1 перед первой половиной:\n  ";
    for (auto iter = D.begin(); iter != D.end(); ++iter) cout << *iter << " ";
    cout << "\n";
}

void task3() {
    cout << "\n=== Задание 3.6 ===\n";
    cout << "Даны два списка: L1 (первый) и L2 (второй).\n";
    cout << "Мы возьмём ПЕРВУЮ половину элементов списка L2\n";
    cout << "и переместим её в НАЧАЛО списка L1.\n\n";

    int s1 = getInt("Введите размер списка L1 (сколько в нём чисел): ");
    while (s1 <= 0) s1 = getInt("  Ой! Размер должен быть больше нуля. Попробуйте ещё раз: ");

    list<int> L1;
    cout << "\nВведите числа для списка L1:\n";
    for (int i = 0; i < s1; ++i) {
        int x = getInt("  Элемент " + to_string(i + 1) + " в L1: ");
        L1.push_back(x);
    }

    int s2 = 0;
    do {
        s2 = getInt("\nВведите чётный размер списка L2: ");
        if (s2 <= 0) cout << "  Ой! Размер должен быть больше нуля.\n";
        else if (s2 % 2 != 0) cout << "  Ой! Размер должен быть чётным (ведь мы будем брать ровно половину).\n";
    } while (s2 <= 0 || s2 % 2 != 0);

    list<int> L2;
    cout << "\nВведите числа для списка L2:\n";
    for (int i = 0; i < s2; ++i) {
        int x = getInt("  Элемент " + to_string(i + 1) + " в L2: ");
        L2.push_back(x);
    }

    auto mid = L2.begin();
    advance(mid, s2 / 2);
    L1.splice(L1.begin(), L2, L2.begin(), mid);

    cout << "\nГотово! Результат:\n";
    cout << "  L1 (первый список, теперь с добавленными элементами): ";
    for (auto it = L1.begin(); it != L1.end(); ++it) cout << *it << " ";
    cout << "\n  L2 (второй список, первая половина ушла в L1):    ";
    for (auto it = L2.begin(); it != L2.end(); ++it) cout << *it << " ";
    cout << "\n";
}

void task4() {
    cout << "\n=== Задание 4.9 ===\n";
    cout << "Мы запишем в текстовый файл N первых прописных букв\n";
    cout << "латинского алфавита: A, B, C, D, ...\n\n";

    string name;
    cout << "Введите имя файла для записи (например, letters.txt): ";
    getline(cin, name);
    if (name.empty()) {
        cout << "  Ой! Имя файла не может быть пустым. Возвращаемся в меню.\n";
        return;
    }

    int N = 0;
    do {
        N = getInt("Сколько букв записать? Введите N (от 1 до 26): ");
        if (N < 1 || N > 26) cout << "  Ой! В латинском алфавите всего 26 букв. Попробуйте от 1 до 26.\n";
    } while (N < 1 || N > 26);

    ofstream fout(name);
    if (!fout.is_open()) {
        cout << "  Не удалось открыть файл '" << name << "' для записи.\n";
        cout << "  Возможно, нет прав на запись или папка не существует.\n";
        return;
    }

    char currentChar = 'A';
    generate_n(ostream_iterator<char>(fout), N, [&currentChar]() {
        return currentChar++;
    });
    fout.close();

    cout << "\nГотово! Записано " << N << " букв в файл '" << name << "'.\n";
}

void task5() {
    cout << "\n=== Задание 5.3 ===\n";
    cout << "Создадим список чисел. Затем удалим из него\n";
    cout << "ПЕРВЫЙ и ПОСЛЕДНИЙ нулевые элементы.\n";
    cout << "Если ноль всего один — удалим только его.\n";
    cout << "Если нулей нет — список не изменится.\n\n";

    int n = getInt("Введите количество чисел в списке: ");
    while (n <= 0) n = getInt("  Ой! Список должен содержать хотя бы одно число. Попробуйте ещё раз: ");

    list<int> L;
    cout << "\nВведите " << n << " чисел:\n";
    for (int i = 0; i < n; ++i) {
        int x = getInt("  Число " + to_string(i + 1) + ": ");
        L.push_back(x);
    }

    auto it1 = find(L.begin(), L.end(), 0);
    auto rit = find(L.rbegin(), L.rend(), 0);

    if (it1 == L.end()) {
        cout << "\nНулевых элементов в списке не обнаружено — ничего не меняем.\n";
    } else if (rit == L.rend()) {
        L.erase(it1);
        cout << "\nНайден всего один ноль — удалили его.\n";
    } else {
        auto it2 = rit.base();
        --it2;
        if (it1 == it2) {
            L.erase(it1);
            cout << "\nНайден всего один ноль — удалили его.\n";
        } else {
            L.erase(it1);
            L.erase(it2);
            cout << "\nУдалены первый и последний нулевые элементы.\n";
        }
    }

    cout << "Список после обработки: ";
    for (auto it = L.begin(); it != L.end(); ++it) cout << *it << " ";
    cout << "\n";
}

void task6() {
    cout << "\n=== Задание 6.3 ===\n";
    cout << "Создадим дек, в котором будет не менее 2*N элементов.\n";
    cout << "Затем заполним:\n";
    cout << "  первые N элементов   -> числами 1, 2, ..., N\n";
    cout << "  последние N элементов -> числами N, N-1, ..., 2, 1\n";
    cout << "(промежуточные элементы между ними останутся как были)\n\n";

    int N = 0;
    do {
        N = getInt("Введите N (больше нуля): ");
        if (N <= 0) cout << "  Ой! N должно быть положительным.\n";
    } while (N <= 0);

    int size = 0;
    do {
        size = getInt("Введите размер дека (должен быть не меньше " + to_string(2 * N) + "): ");
        if (size < 2 * N) cout << "  Ой! Нужно хотя бы " << 2 * N << ", чтобы хватило места и в начале, и в конце.\n";
    } while (size < 2 * N);

    deque<int> D;
    cout << "\nВведите " << size << " чисел для дека:\n";
    for (int i = 0; i < size; ++i) {
        int x = getInt("  Элемент " + to_string(i + 1) + ": ");
        D.push_back(x);
    }

    int val1 = 1, val2 = 1;
    generate(D.begin(), D.begin() + N, [&val1]() { return val1++; });
    generate(D.rbegin(), D.rbegin() + N, [&val2]() { return val2++; });

    cout << "\nГотово! Дек после заполнения:\n  ";
    for (auto it = D.begin(); it != D.end(); ++it) cout << *it << " ";
    cout << "\n";
}

void task7() {
    cout << "\n=== Задание 7.13 ===\n";
    cout << "Дан вектор, размер которого кратен 3.\n";
    cout << "Известно, что КАЖДАЯ ТРЕТЬ уже отсортирована по возрастанию\n";
    cout << "(например: 1 3 5 | 2 4 6 | 0 7 8).\n";
    cout << "Мы сольём все три части в один полностью отсортированный вектор.\n\n";

    int size = 0;
    do {
        size = getInt("Введите размер вектора (кратный 3): ");
        if (size <= 0) cout << "  Ой! Размер должен быть положительным.\n";
        else if (size % 3 != 0) cout << "  Ой! Размер должен делиться на 3 без остатка.\n";
    } while (size <= 0 || size % 3 != 0);

    vector<int> V;
    cout << "\nВведите " << size << " чисел (каждая треть должна быть уже отсортирована!):\n";
    for (int i = 0; i < size; ++i) {
        int x = getInt("  Элемент " + to_string(i + 1) + ": ");
        V.push_back(x);
    }

    auto mid1 = V.begin() + size / 3;
    auto mid2 = V.begin() + 2 * size / 3;
    inplace_merge(V.begin(), mid1, mid2);
    inplace_merge(V.begin(), mid2, V.end());

    cout << "\nГотово! Вектор после сортировки:\n  ";
    for (auto it = V.begin(); it != V.end(); ++it) cout << *it << " ";
    cout << "\n";
}

void task8() {
    cout << "\n=== Задание 8.2 ===\n";
    cout << "Дан список английских слов (заглавными буквами).\n";
    cout << "Для каждой ПАРЫ соседних слов построим новую строку:\n";
    cout << "  первая буква ЛЕВОГО слова + последняя буква ПРАВОГО.\n";
    cout << "Пример: ABC, DEF -> AF\n\n";

    int n = getInt("Сколько слов в списке? (минимум 2): ");
    while (n < 2) n = getInt("  Ой! Нужно хотя бы 2 слова, ведь мы работаем с парами. Введите снова: ");

    list<string> L;
    cout << "\nВведите " << n << " слов английскими буквами (без цифр и символов):\n";
    for (int i = 0; i < n; ++i) {
        L.push_back(getWord("  Слово " + to_string(i + 1) + ": "));
    }

    deque<string> D;
    auto myFunc = [](const string& a, const string& b) {
        return string(1, b[0]) + a[a.length() - 1];
    };

    adjacent_difference(L.begin(), L.end(), back_inserter(D), myFunc);
    if (!D.empty()) {
        D.erase(D.begin());
    }

    cout << "\nГотово! Полученные строки:\n  ";
    for (const string& s : D) cout << s << " ";
    cout << "\n";
}

void task9() {
    cout << "\n=== Задание 9.2 ===\n";
    cout << "Дан вектор-образец V0 и набор векторов V1, V2, ..., VN.\n";
    cout << "Найдём, сколько векторов Vi содержат ВСЕ элементы V0\n";
    cout << "(с учётом повторений).\n\n";

    int s0 = getInt("Введите размер вектора V0 (образца): ");
    while (s0 <= 0) s0 = getInt("  Ой! Размер должен быть положительным. Попробуйте ещё раз: ");

    vector<int> V0;
    cout << "\nВведите " << s0 << " чисел для вектора V0:\n";
    for (int i = 0; i < s0; ++i) {
        V0.push_back(getInt("  Элемент " + to_string(i + 1) + " в V0: "));
    }

    int N = getInt("\nСколько векторов Vi будем проверять? Введите N: ");
    while (N <= 0) N = getInt("  Ой! N должно быть положительным. Попробуйте ещё раз: ");

    multiset<int> set0(V0.begin(), V0.end());
    int count = 0;

    for (int i = 0; i < N; ++i) {
        cout << "\n--- Вектор V" << i + 1 << " ---\n";
        int s = 0;
        do {
            s = getInt("  Введите размер вектора V" + to_string(i + 1) + " (не меньше " + to_string(s0) + "): ");
            if (s < s0) cout << "  Ой! По условию размер не может быть меньше размера V0 (" << s0 << ").\n";
        } while (s < s0);

        vector<int> Vi;
        for (int j = 0; j < s; ++j) {
            Vi.push_back(getInt("  Элемент " + to_string(j + 1) + " в V" + to_string(i + 1) + ": "));
        }

        multiset<int> setI(Vi.begin(), Vi.end());
        bool ok = includes(setI.begin(), setI.end(), set0.begin(), set0.end());
        if (ok) {
            count++;
            cout << "  ✓ Вектор V" << i + 1 << " содержит все элементы V0.\n";
        } else {
            cout << "  ✗ Вектор V" << i + 1 << " НЕ содержит всех элементов V0.\n";
        }
    }

    cout << "\nГотово! Итог: " << count << " из " << N << " векторов подошли.\n";
}

void task10() {
    cout << "\n=== Задание 10.3 ===\n";
    cout << "Сгруппируем числа по ПОСЛЕДНЕЙ цифре.\n";
    cout << "Пример: 12 и 22 попадут в группу «2», 7 — в группу «7».\n\n";

    int n = getInt("Сколько чисел в векторе? ");
    while (n <= 0) n = getInt("  Ой! Нужно хотя бы одно число. Попробуйте ещё раз: ");

    vector<int> V;
    cout << "\nВведите " << n << " чисел:\n";
    for (int i = 0; i < n; ++i) {
        V.push_back(getInt("  Число " + to_string(i + 1) + ": "));
    }

    multimap<int, int> M;
    for (int x : V) {
        M.insert({abs(x) % 10, x});
    }

    cout << "\nГотово! Результат группировки:\n";
    cout << "  Последняя цифра | Само число\n";
    cout << "  ----------------+-----------\n";
    for (auto it = M.begin(); it != M.end(); ++it) {
        cout << "         " << it->first << "        |    " << it->second << "\n";
    }
}

int main() {
    while (true) {
        cout << "-------------------------------------------- \n";
        cout << "1. Чтение чисел из файла \n";
        cout << "2. Вставка -1 перед первой половиной дека \n";
        cout << "3. Перенос половины L2 в начало L1 \n";
        cout << "4. Запись N прописных латинских букв в файл \n";
        cout << "5. Удаление первого и последнего нуля \n";
        cout << "6. Заполнение дека по краям \n";
        cout << "7. Слияние трёх отсортированных частей \n";
        cout << "8. Склейка соседних слов \n";
        cout << "9. Поиск векторов, содержащих V0 \n";
        cout << "10. Группировка чисел по последней цифре \n";
        cout << " 0. Выход \n";

        int choice = getInt("Ваш выбор: ");

        if (choice == 0) {
            cout << "\nДо встречи! Удачи на защите лабы.\n";
            break;
        }

        switch (choice) {
            case 1:  task1();  break;
            case 2:  task2();  break;
            case 3:  task3();  break;
            case 4:  task4();  break;
            case 5:  task5();  break;
            case 6:  task6();  break;
            case 7:  task7();  break;
            case 8:  task8();  break;
            case 9:  task9();  break;
            case 10: task10(); break;
            default: cout << "\nОй! Такого пункта нет. Выберите число от 0 до 10.\n"; break;
        }

        cout << "\nНажмите Enter, чтобы вернуться в меню...";
        cin.get();
    }
    return 0;
}
