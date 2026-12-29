/* cf-test
purpose = "A required constant evaluation cannot wait for a later definition."
clauses = ["class.base.init", "expr.const"]
mode = "diagnose"
code = "E.lookup.name"
*/
struct T;
template<class U> struct Handle {
  int n;
  constexpr Handle() : n(U::k) {} // cf-fail
};
struct Box {
  Handle<T> h;
  Box() = default;
};
static_assert(Box{}.h.n == 42);
struct T {
  static constexpr int k = 42;
};
int main() { return Box{}.h.n; }
