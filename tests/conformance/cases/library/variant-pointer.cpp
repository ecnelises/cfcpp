/* cf-test
purpose = "Conversion from a string literal to bool is excluded by list initialization"
clauses = ["variant.ctor","dcl.init.list"]
mode = "run"
result = 42
hosted = true
*/
#include <variant>
int main() {
  std::variant<bool, const char *> x = "abc";
  return x.index() == 1 && std::get<1>(x)[1] == 'b' ? 42 : 1;
}
