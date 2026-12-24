/* cf-test
purpose = "A constexpr local can hold a reflection"
clauses = ["expr.reflect", "expr.const.reflect"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  constexpr auto i = ^^int;
  static_assert(i == ^^int);
  return 42;
}
