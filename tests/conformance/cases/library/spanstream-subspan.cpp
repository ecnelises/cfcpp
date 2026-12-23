/* cf-test
purpose = "Confine all extraction to the given subspan."
clauses = ["ispanstream.cons"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <spanstream>
#include <string_view>
#include <utility>
#include <limits>
#include <type_traits>
int main() {
  char text[] = "xx42xy";
  std::span<char> block(text + 2, 2);
  std::ispanstream s(block);
  int answer = 0;
  s >> answer;
  return s.eof() && !s.fail() ? answer : 0;
}
