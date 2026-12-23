/* cf-test
purpose = "The contiguous range constructor refers to the original vector storage."
clauses = ["string.view.cons"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <string_view>
#include <vector>
int main() {
  std::vector<char> v = {'a', 'b', 'c'};
  std::string_view s(v);
  return s.size() == 3 && s.data() == v.data() && s == "abc" ? 42 : 1;
}
