/* cf-test
purpose = "After concatenation the string literal operator sees embedded zeros and the length excluding the terminator."
clauses = ["lex.ext","lex.string","over.literal"]
mode = "run"
result = 42
*/
#include <cstddef>
constexpr int operator""_count(const char* s,std::size_t n) {
  return s[1]==0 && s[3]==0 ? n : 0;
}
constexpr int operator""_digit(char ch) { return ch-'0'; }
int main() { return "a\0" "b"_count * '7'_digit * 2; }
