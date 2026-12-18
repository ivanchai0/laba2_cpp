#include "solutions.h"

#include <algorithm>
#include <cstddef>
#include <cstdlib>
#include <deque>
#include <iterator>
#include <list>
#include <map>
#include <numeric>
#include <set>
#include <string>
#include <utility>
#include <vector>

namespace lab2 {

namespace {

int Sign(int x) { return (x > 0) - (x < 0); }

}  // namespace

std::vector<int> LoadNumbers(std::istream* in) {
  // лишние скобки нужны, чтобы это не считалось объявлением функции
  std::vector<int> numbers((std::istream_iterator<int>(*in)),
                           std::istream_iterator<int>());
  return numbers;
}

void InsertMinusOneBeforeFirstHalf(std::deque<int>* d) {
  const std::size_t half = d->size() / 2;
  // i указывает на начало второй половины
  auto i = d->begin() + static_cast<std::ptrdiff_t>(half);
  for (std::size_t k = 0; k < half; ++k) {
    i = d->insert(--i, -1);
  }
}

void MoveFirstHalfToFront(std::list<int>* to, std::list<int>* from) {
  auto middle = from->begin();
  std::advance(middle, from->size() / 2);
  to->splice(to->begin(), *from, from->begin(), middle);
}

void WriteLetters(std::ostream* out, int n) {
  char letter = 'A';
  std::generate_n(std::ostream_iterator<char>(*out), n,
                  [&letter]() { return letter++; });
}

void RemoveFirstAndLastZero(std::list<int>* l) {
  auto first = std::find(l->begin(), l->end(), 0);
  if (first == l->end()) {
    return;
  }
  auto reverse_last = std::find(l->rbegin(), l->rend(), 0);
  // base() указывает на элемент правее, поэтому сначала ++
  auto last = (++reverse_last).base();
  if (last != first) {
    l->erase(last);
  }
  l->erase(first);
}

void FillWithSequences(std::deque<int>* d, int n) {
  int value = 0;
  auto next = [&value]() { return ++value; };
  std::generate(d->begin(), d->begin() + n, next);
  value = 0;
  std::generate(d->rbegin(), d->rbegin() + n, next);
}

bool AreThirdsSorted(const std::vector<int>& v) {
  const auto third = static_cast<std::ptrdiff_t>(v.size() / 3);
  return std::is_sorted(v.begin(), v.begin() + third) &&
         std::is_sorted(v.begin() + third, v.begin() + 2 * third) &&
         std::is_sorted(v.begin() + 2 * third, v.end());
}

void GroupBySign(std::vector<int>* v) {
  const auto third = static_cast<std::ptrdiff_t>(v->size() / 3);
  auto compare_by_sign = [](int a, int b) { return Sign(a) < Sign(b); };
  std::inplace_merge(v->begin(), v->begin() + third, v->begin() + 2 * third,
                     compare_by_sign);
  std::inplace_merge(v->begin(), v->begin() + 2 * third, v->end(),
                     compare_by_sign);
}

std::deque<std::string> MakePairStrings(const std::list<std::string>& words) {
  std::deque<std::string> result;
  // первый элемент результата - копия первого слова, его удалим
  std::adjacent_difference(
      words.begin(), words.end(), std::back_inserter(result),
      [](const std::string& right, const std::string& left) {
        return std::string(1, left.front()) + right.back();
      });
  if (!result.empty()) {
    result.erase(result.begin());
  }
  return result;
}

int CountContainingAll(const std::vector<int>& v0,
                       const std::vector<std::vector<int>>& vectors) {
  const std::multiset<int> required(v0.begin(), v0.end());
  int count = 0;
  for (const std::vector<int>& v : vectors) {
    const std::multiset<int> current(v.begin(), v.end());
    if (std::includes(current.begin(), current.end(), required.begin(),
                      required.end())) {
      ++count;
    }
  }
  return count;
}

std::multimap<int, int> GroupByLastDigit(const std::vector<int>& v) {
  std::multimap<int, int> groups;
  for (auto i = v.begin(); i != v.end(); ++i) {
    groups.insert(std::make_pair(std::abs(*i % 10), *i));
  }
  return groups;
}

}  // namespace lab2
