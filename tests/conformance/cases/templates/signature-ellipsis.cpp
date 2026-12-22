/* cf-test
purpose = "A variadic function type is distinct from its fixed-arity counterpart"
clauses = ["temp.deduct.type"]
mode = "run"
result = 42
*/
template <class> struct Trait {
  static constexpr int n = -1;
};
template <class R, class... A> struct Trait<R(A..., ...)> {
  static constexpr int n = sizeof...(A);
};
static_assert(Trait<int(int, ...)>::n == 1);
static_assert(Trait<int(int)>::n == -1);
int main() { return 42; }
