/* cf-test
purpose = "Include the destruction of a class-valued result in noexcept."
clauses = ["temp.inst","expr.unary.noexcept"]
mode = "run"
result = 42
*/
template <class T> struct Y {
  ~Y() noexcept(false) {}
};
Y<int> f() noexcept;
static_assert(!noexcept(f()));
int main() { return 42; }
