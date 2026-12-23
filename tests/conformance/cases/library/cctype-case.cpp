/* cf-test
purpose = "Map ASCII letters and preserve all other bytes and EOF in the initial locale."
clauses = ["cctype.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <cctype>
int main() {
  for (int i = -1; i <= 255; ++i) {
    if (std::toupper(i) != (i >= 'a' && i <= 'z' ? i - 32 : i))
      return 0;
    if (std::tolower(i) != (i >= 'A' && i <= 'Z' ? i + 32 : i))
      return 1;
  }
  return 42;
}
