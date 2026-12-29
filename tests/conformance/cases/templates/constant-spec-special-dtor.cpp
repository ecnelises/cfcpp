/* cf-test
purpose = "A destructor uses its substituted non-throwing specification."
clauses = ["except.spec", "expr.const"]
mode = "run"
result = 42
*/
template<int N> struct X {
  ~X() noexcept(N) {}
};
int main() {
  X<1> x;
  return noexcept(x.~X()) ? 42 : 1;
}
