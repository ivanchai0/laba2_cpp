#ifndef LAB2_SOLUTIONS_H_
#define LAB2_SOLUTIONS_H_

#include <deque>
#include <istream>
#include <list>
#include <map>
#include <ostream>
#include <string>
#include <vector>

namespace lab2 {

std::vector<int> LoadNumbers(std::istream* in);

void InsertMinusOneBeforeFirstHalf(std::deque<int>* d);

void MoveFirstHalfToFront(std::list<int>* to, std::list<int>* from);

void WriteLetters(std::ostream* out, int n);

void RemoveFirstAndLastZero(std::list<int>* l);

void FillWithSequences(std::deque<int>* d, int n);

bool AreThirdsSorted(const std::vector<int>& v);

void GroupBySign(std::vector<int>* v);

std::deque<std::string> MakePairStrings(const std::list<std::string>& words);

int CountContainingAll(const std::vector<int>& v0,
                       const std::vector<std::vector<int>>& vectors);

std::multimap<int, int> GroupByLastDigit(const std::vector<int>& v);

}  // namespace lab2

#endif  // LAB2_SOLUTIONS_H_
