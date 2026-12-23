/* cf-test
purpose = "Bind a const reference to a temporary in a constant expression"
clauses = ["dcl.fct","expr.const"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int x;
  constexpr int read(this const S &self) { return self.x; }
};
static_assert(S{42}.read() == 42);
int main() {
  const S s{42};
  return s.read();
}
