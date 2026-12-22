/* cf-test
purpose = "The function type pattern can include const, a ref-qualifier and noexcept"
clauses = ["temp.deduct.type"]
mode = "run"
result = 42
*/
template <class T> struct A {};
template <class R, class... T> struct A<R(T...) const & noexcept> {
  static constexpr int n = sizeof...(T);
};
static_assert(A < int(int, char) const & noexcept > ::n == 2);
int main() { return 42; }
