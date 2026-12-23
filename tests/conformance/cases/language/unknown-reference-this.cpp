/* cf-test
purpose = "Model the implicit object within a member static assertion."
clauses = ["expr.const"]
mode = "run"
result = 42
years = [23,26]
*/
struct X {
  int i;
  constexpr int n() const { return 42; }
  int f() {
    static_assert(n() == 42);
    static_assert(this->n() == 42);
    return n();
  }
};
int main() {
  X x{1};
  return x.f();
}
