#ifndef LAB2_INPUT_H_
#define LAB2_INPUT_H_

#include <string>
#include <vector>

namespace lab2 {

constexpr int kMaxValue = 1000000;

std::string ReadLine(const std::string& prompt);

std::string ReadName(const std::string& prompt);

std::string ReadWord(const std::string& prompt);

int ReadInt(const std::string& prompt, int min, int max);

std::vector<int> ReadVector(const std::string& title, int min_size,
                            int max_size, int multiple_of = 1);

}  // namespace lab2

#endif  // LAB2_INPUT_H_
