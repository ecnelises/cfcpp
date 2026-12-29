/* cf-test
purpose = "Defaulted equality can state an exception condition using a template parameter."
clauses = ["except.spec", "expr.const", "class.compare.default"]
mode = "run"
result = 42
*/
template<int N> struct X {
  bool operator==(const X &) const noexcept(N) = default;
};
int main() {
  X<1> x;
  return noexcept(x == x) ? 42 : 1;
}
