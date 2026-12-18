#include "input.h"

#include <cctype>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace lab2 {

std::string ReadLine(const std::string& prompt) {
  std::cout << prompt;
  std::string line;
  if (!std::getline(std::cin, line)) {
    throw std::runtime_error("Ввод прерван.");
  }
  return line;
}

std::string ReadName(const std::string& prompt) {
  while (true) {
    std::string line = ReadLine(prompt);
    if (line.find_first_not_of(" \t") != std::string::npos) {
      return line;
    }
    std::cout << "Ошибка: строка не должна быть пустой.\n";
  }
}

std::string ReadWord(const std::string& prompt) {
  while (true) {
    std::string word = ReadLine(prompt);
    bool correct = !word.empty();
    for (char c : word) {
      if (!std::isalpha(static_cast<unsigned char>(c))) {
        correct = false;
      }
    }
    if (correct) {
      return word;
    }
    std::cout << "Ошибка: нужно слово из латинских букв без пробелов.\n";
  }
}

int ReadInt(const std::string& prompt, int min, int max) {
  while (true) {
    std::istringstream stream(ReadLine(prompt));
    int value = 0;
    // после числа не должно остаться лишних символов
    if (stream >> value && (stream >> std::ws).eof() && value >= min &&
        value <= max) {
      return value;
    }
    std::cout << "Ошибка: введите целое число от " << min << " до " << max
              << ".\n";
  }
}

std::vector<int> ReadVector(const std::string& title, int min_size,
                            int max_size, int multiple_of) {
  int count = 0;
  while (true) {
    count = ReadInt("Количество элементов " + title + ": ", 0, max_size);
    if (count >= min_size && count % multiple_of == 0) {
      break;
    }
    std::cout << "Ошибка: нужно не меньше " << min_size << " элементов";
    if (multiple_of > 1) {
      std::cout << ", количество должно делиться на " << multiple_of;
    }
    std::cout << ".\n";
  }

  std::vector<int> numbers;
  for (int i = 0; i < count; ++i) {
    numbers.push_back(ReadInt("Элемент " + std::to_string(i + 1) + ": ",
                              -kMaxValue, kMaxValue));
  }
  return numbers;
}

}  // namespace lab2
