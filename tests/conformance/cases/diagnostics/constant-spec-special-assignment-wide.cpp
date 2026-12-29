/* cf-test
purpose = "A defaulted copy assignment cannot bypass narrowing."
clauses = ["except.spec", "expr.const"]
mode = "diagnose"
code = "E.init.narrowing"
*/
template<int N> struct X {
  X &operator=(const X &) noexcept(N) = default;
};
int main() {
  X<42> x; // cf-fail
  return noexcept(x = x) ? 42 : 1;
}
