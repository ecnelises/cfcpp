/* cf-test
purpose = "Resolve a nested enumeration as the qualifier."
clauses = ["basic.lookup.qual"]
mode = "run"
result = 42
*/
struct S {
  enum class Color : unsigned { red = 42, blue = 0 };
};
template<class T> constexpr auto get() { return T::red; }
int main() { return int(get<S::Color>()); }
