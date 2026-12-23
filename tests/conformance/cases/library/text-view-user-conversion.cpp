/* cf-test
purpose = "Exclude the range constructor if the range has a member conversion to the requested view."
clauses = ["string.view.cons","class.conv.fct"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <string_view>
struct S {
  char str[3];
  constexpr char *begin() { return str; }
  constexpr char *end() { return str + 3; }
  constexpr operator std::string_view() const {
    return std::string_view(str, 1);
  }
};
int main() {
  S s{{'a', 'b', 'c'}};
  std::string_view v(s);
  return v == "a" ? 42 : 1;
}
