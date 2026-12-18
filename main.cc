#include <exception>
#include <iostream>

#include "input.h"
#include "tasks.h"

int main() {
  try {
    while (true) {
      std::cout << "\n===== Лабораторная работа №2 (STL), вариант 3 =====\n"
                << "1  - Задание 1.1: числа из файла в вектор\n"
                << "2  - Задание 2.8: вставка -1 в дек\n"
                << "3  - Задание 3.6: перенос половины списка\n"
                << "4  - Задание 4.9: буквы в файл\n"
                << "5  - Задание 5.3: удаление нулей из списка\n"
                << "6  - Задание 6.3: заполнение дека\n"
                << "7  - Задание 7.13: слияние третей вектора\n"
                << "8  - Задание 8.2: строки по парам слов\n"
                << "9  - Задание 9.2: векторы и мультимножества\n"
                << "10 - Задание 10.3: группировка по последней цифре\n"
                << "0  - Выход\n";
      switch (lab2::ReadInt("Ваш выбор: ", 0, 10)) {
        case 1:
          lab2::RunTask1();
          break;
        case 2:
          lab2::RunTask2();
          break;
        case 3:
          lab2::RunTask3();
          break;
        case 4:
          lab2::RunTask4();
          break;
        case 5:
          lab2::RunTask5();
          break;
        case 6:
          lab2::RunTask6();
          break;
        case 7:
          lab2::RunTask7();
          break;
        case 8:
          lab2::RunTask8();
          break;
        case 9:
          lab2::RunTask9();
          break;
        case 10:
          lab2::RunTask10();
          break;
        default:
          return 0;
      }
    }
  } catch (const std::exception& error) {
    std::cout << "\nОшибка: " << error.what() << '\n';
    return 1;
  }
}
