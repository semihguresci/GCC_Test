#ifndef REVERSE_STRING_HPP
#define REVERSE_STRING_HPP
#include <algorithm>
#include <string>

// Function to reverse a string in place
inline void reverse_string(std::string& str)
{
  std::reverse(str.begin(), str.end());
}
#endif // !REVERSE_STRING_HPP
