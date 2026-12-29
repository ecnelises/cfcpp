/* cf-test
purpose = "Require the initializer in a constant expression after completion."
clauses = ["class.base.init", "expr.const"]
mode = "run"
result = 42
*/
struct T;
template<class U> struct Handle {
  int n;
  constexpr Handle() : n(U::k) {}
};
struct Box {
  Handle<T> h;
  Box() = default;
};
struct T {
  static constexpr int k = 42;
};
static_assert(Box{}.h.n == 42);
int main() { return Box{}.h.n; }
