/* cf-test
purpose = "Treat a binary prefix as a leading zero before C++26."
clauses = ["cinttypes.syn"]
mode = "run"
result = 42
years = [20, 23]
hosted = true
*/
#include <cinttypes>
int main() {
  char *end;
  auto x = std::strtoimax("0b101010", &end, 0);
  return !x && *end == 'b' ? 42 : 1;
}
