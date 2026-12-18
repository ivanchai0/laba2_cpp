#ifndef LAB2_PRINT_H_
#define LAB2_PRINT_H_

#include <algorithm>
#include <iostream>
#include <iterator>
#include <string>

namespace lab2 {

template <typename Iterator>
void PrintRange(const std::string& title, Iterator first, Iterator last) {
  using Value = typename std::iterator_traits<Iterator>::value_type;
  std::cout << title;
  if (first == last) {
    std::cout << "(пусто)\n";
    return;
  }
  std::copy(first, last, std::ostream_iterator<Value>(std::cout, " "));
  std::cout << '\n';
}

template <typename Container>
void Print(const std::string& title, const Container& container) {
  PrintRange(title, container.begin(), container.end());
}

}  // namespace lab2

#endif  // LAB2_PRINT_H_
