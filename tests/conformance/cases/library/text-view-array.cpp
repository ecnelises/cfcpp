/* cf-test
purpose = "Deduce a view from a contiguous character array including a null element."
clauses = ["string.view.cons","string.view.deduct"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <string_view>
#include <array>
int main() {
  std::array<char, 3> a{'a', 0, 'c'};
  std::basic_string_view s(a);
  return s.size() == 3 && s.data() == a.data() && s[2] == 'c' ? 42 : 1;
}
