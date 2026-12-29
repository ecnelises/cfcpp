/* cf-test
purpose = "A representable condition makes a default constructor non-throwing."
clauses = ["except.spec", "expr.const"]
mode = "run"
result = 42
*/
template<int N> struct X {
  X() noexcept(N) {}
};
int main() {
  X<1> x;
  return noexcept(X<1>{}) ? 42 : 1;
}
