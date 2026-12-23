/* cf-test
purpose = "Use a constexpr explicit conversion in a contextual bool expression"
clauses = ["dcl.fct","class.conv.fct","expr.const"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int x;
  constexpr explicit operator bool(this const auto &self) { return self.x > 0; }
};
static_assert(bool(S{42}));
int main() { return S{40} ? 42 : 0; }
