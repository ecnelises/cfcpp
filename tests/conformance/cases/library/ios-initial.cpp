/* cf-test
purpose = "Check the initial formatting, locale, exception mask and buffer state."
clauses = ["basic.ios.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <ios>
int main() {
  std::ios s(nullptr);
  using B = std::ios_base;
  return s.flags() == (B::dec | B::skipws) && s.width() == 0 &&
                 s.precision() == 6 && s.fill() == ' ' && s.tie() == nullptr &&
                 s.rdbuf() == nullptr && s.getloc() == std::locale() &&
                 s.exceptions() == B::goodbit
             ? 42
             : 1;
}
