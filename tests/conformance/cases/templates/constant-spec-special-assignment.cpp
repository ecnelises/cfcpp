/* cf-test
purpose = "A defaulted assignment operator keeps a representable substituted specification."
clauses = ["except.spec", "expr.const"]
mode = "run"
result = 42
*/
template<int N> struct X {
  X &operator=(const X &) noexcept(N) = default;
};
int main() {
  X<1> x;
  return noexcept(x = x) ? 42 : 1;
}
