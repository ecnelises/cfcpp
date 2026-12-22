/* cf-test
purpose = "A contiguous iterator and sentinel pair deduces a character view with the exact distance."
clauses = ["string.view.deduct","string.view.cons"]
mode = "run"
result = 42
*/
#include <string_view>
#include <type_traits>
int main() {
  const char s[]="abc";
  std::basic_string_view v(s,s+3);
  static_assert(std::is_same_v<decltype(v), std::string_view>);
  return v.size()*14;
}
