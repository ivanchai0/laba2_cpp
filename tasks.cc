#include "tasks.h"

#include <algorithm>
#include <deque>
#include <fstream>
#include <iostream>
#include <iterator>
#include <list>
#include <map>
#include <string>
#include <vector>

#include "input.h"
#include "print.h"
#include "solutions.h"

namespace lab2 {

namespace {

bool PrepareFile(const std::string& name) {
  if (std::ifstream(name)) {
    return true;
  }
  std::cout << "Файл \"" << name << "\" не найден.\n"
            << "1 - создать его из введённых чисел, 0 - отмена\n";
  if (ReadInt("Ваш выбор: ", 0, 1) == 0) {
    return false;
  }
  const std::vector<int> numbers = ReadVector("для файла", 0, 50);
  std::ofstream out(name);
  std::copy(numbers.begin(), numbers.end(),
            std::ostream_iterator<int>(out, " "));
  out.close();
  if (!std::ifstream(name)) {
    std::cout << "Ошибка: не удалось создать файл.\n";
    return false;
  }
  return true;
}

}  // namespace

void RunTask1() {
  std::cout << "\n=== Задание 1.1 ===\n"
            << "Числа из файла записываются в вектор V и выводятся.\n";
  const std::string name = ReadName("Имя файла: ");
  if (!PrepareFile(name)) {
    return;
  }
  std::ifstream file(name);
  const std::vector<int> v = LoadNumbers(&file);
  if (!file.eof()) {
    std::cout << "Ошибка: в файле есть не только целые числа.\n";
    return;
  }
  Print("Вектор V: ", v);
}

void RunTask2() {
  std::cout << "\n=== Задание 2.8 ===\n"
            << "В дек D перед каждым элементом первой половины вставляется "
               "-1.\n";
  const std::vector<int> numbers = ReadVector("дека D", 2, 50, 2);
  std::deque<int> d(numbers.begin(), numbers.end());
  Print("Было:  ", d);
  InsertMinusOneBeforeFirstHalf(&d);
  Print("Стало: ", d);
}

void RunTask3() {
  std::cout << "\n=== Задание 3.6 ===\n"
            << "Первая половина списка L2 переносится в начало списка L1.\n";
  const std::vector<int> first = ReadVector("списка L1", 0, 50);
  const std::vector<int> second = ReadVector("списка L2", 2, 50, 2);
  std::list<int> l1(first.begin(), first.end());
  std::list<int> l2(second.begin(), second.end());
  Print("L1 было:  ", l1);
  Print("L2 было:  ", l2);
  MoveFirstHalfToFront(&l1, &l2);
  Print("L1 стало: ", l1);
  Print("L2 стало: ", l2);
}

void RunTask4() {
  std::cout << "\n=== Задание 4.9 ===\n"
            << "В файл записываются N начальных прописных букв алфавита.\n";
  const std::string name = ReadName("Имя файла: ");
  const int n = ReadInt("N (от 1 до 26): ", 1, 26);
  std::ofstream out(name);
  if (!out) {
    std::cout << "Ошибка: не удалось открыть файл для записи.\n";
    return;
  }
  WriteLetters(&out, n);
  out.close();

  std::ifstream in(name);
  std::cout << "В файле записано: ";
  std::copy(std::istream_iterator<char>(in), std::istream_iterator<char>(),
            std::ostream_iterator<char>(std::cout));
  std::cout << '\n';
}

void RunTask5() {
  std::cout << "\n=== Задание 5.3 ===\n"
            << "Из списка L удаляются первый и последний нулевые элементы.\n";
  const std::vector<int> numbers = ReadVector("списка L", 0, 50);
  std::list<int> l(numbers.begin(), numbers.end());
  Print("Было:  ", l);
  RemoveFirstAndLastZero(&l);
  Print("Стало: ", l);
}

void RunTask6() {
  std::cout << "\n=== Задание 6.3 ===\n"
            << "Первые N элементов дека D: 1..N, последние N: N..1.\n";
  const int n = ReadInt("N (от 1 до 20): ", 1, 20);
  const std::vector<int> numbers = ReadVector("дека D", 2 * n, 100);
  std::deque<int> d(numbers.begin(), numbers.end());
  Print("Было:  ", d);
  FillWithSequences(&d, n);
  Print("Стало: ", d);
}

void RunTask7() {
  std::cout << "\n=== Задание 7.13 ===\n"
            << "В векторе V каждая треть упорядочена по возрастанию.\n"
            << "Нужно расположить сначала отрицательные, затем нулевые, "
               "затем положительные элементы.\n";
  std::vector<int> v;
  while (true) {
    v = ReadVector("вектора V", 3, 60, 3);
    if (AreThirdsSorted(v)) {
      break;
    }
    std::cout << "Ошибка: каждая треть должна быть упорядочена по "
                 "возрастанию. Введите вектор заново.\n";
  }
  Print("Было:  ", v);
  GroupBySign(&v);
  Print("Стало: ", v);
}

void RunTask8() {
  std::cout << "\n=== Задание 8.2 ===\n"
            << "Для каждой пары соседних слов списка L в дек D записывается "
               "строка: первая буква левого слова + последняя буква "
               "правого.\n";
  const int count = ReadInt("Количество слов (от 2 до 20): ", 2, 20);
  std::vector<std::string> words;
  for (int i = 0; i < count; ++i) {
    words.push_back(ReadWord("Слово " + std::to_string(i + 1) + ": "));
  }
  const std::list<std::string> l(words.begin(), words.end());
  const std::deque<std::string> d = MakePairStrings(l);
  Print("Список L: ", l);
  Print("Дек D:    ", d);
}

void RunTask9() {
  std::cout << "\n=== Задание 9.2 ===\n"
            << "Считается, в скольких векторах V1..VN есть все элементы "
               "вектора V0 (с учётом повторов).\n";
  const std::vector<int> v0 = ReadVector("вектора V0", 1, 20);
  const int n = ReadInt("N (от 1 до 10): ", 1, 10);
  std::vector<std::vector<int>> vectors;
  for (int i = 1; i <= n; ++i) {
    std::cout << "Вектор V" << i << " (не меньше " << v0.size()
              << " элементов)\n";
    vectors.push_back(ReadVector("вектора V" + std::to_string(i),
                                 static_cast<int>(v0.size()), 30));
  }
  std::cout << "Подходящих векторов: " << CountContainingAll(v0, vectors)
            << '\n';
}

void RunTask10() {
  std::cout << "\n=== Задание 10.3 ===\n"
            << "Элементы вектора V группируются по последней цифре.\n";
  const std::vector<int> v = ReadVector("вектора V", 1, 50);
  const std::multimap<int, int> groups = GroupByLastDigit(v);
  std::cout << "Ключ (последняя цифра) - элемент:\n";
  for (auto i = groups.begin(); i != groups.end(); ++i) {
    std::cout << i->first << " - " << i->second << '\n';
  }
}

}  // namespace lab2
