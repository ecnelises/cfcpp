/* cf-test
purpose = "A defaulted comparison cannot bypass narrowing of a written exception specification."
clauses = ["except.spec", "expr.const", "class.compare.default"]
mode = "diagnose"
code = "E.init.narrowing"
*/
template<int N> struct X {
  bool operator==(const X &) const noexcept(N) = default;
};
int main() {
  X<42> x; // cf-fail
  return noexcept(x == x) ? 42 : 1;
}
