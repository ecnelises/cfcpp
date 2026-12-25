/* cf-test
purpose = "Conditions and logical operators contextually convert a nullptr_t operand and preserve short circuiting."
clauses = ["conv", "dcl.init", "expr.log.and", "expr.log.or"]
mode = "run"
result = 42
*/
constexpr bool choose = nullptr ? true : false;
static_assert(!choose);
int main() {
  int calls = 0;
  auto next = [&]() { ++calls; return nullptr; };
  if (next()) return 1;
  if (next() && next()) return 2;
  if (next() || next()) return 3;
  return 38 + calls;
}
