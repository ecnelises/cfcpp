/* cf-test
purpose = "Clamp a view subview to the available suffix and preserve the address."
clauses = ["string.view.ops"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <string_view>
int main() {
  std::string_view s = "hello";
  auto v = s.subview(2, 30);
  return v == "llo" && v.data() == s.data() + 2 ? 42 : 1;
}
