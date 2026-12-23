/* cf-test
purpose = "Construct a counted substring directly from an rvalue."
clauses = ["string.cons"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <string>
int main() {
  std::string a = "abcdef";
  std::string x(std::move(a), 2, 2);
  return x == "cd" ? 42 : 1;
}
