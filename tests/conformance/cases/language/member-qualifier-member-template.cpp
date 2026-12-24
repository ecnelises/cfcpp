/* cf-test
purpose = "Parse a dependent template qualifier followed by an explicit member template-id."
clauses = ["expr.ref", "basic.lookup.qual", "temp.local", "temp.names"]
mode = "run"
result = 42
*/
namespace lib {
template <class T> struct Base {
  template <int I> constexpr int add(T t) { return I + t; }
};
} // namespace lib
struct Wrapped : lib::Base<int> {};
template <class T> constexpr int f(T &v) {
  return v.template Base<int>::template add<15>(27);
}
constexpr int check() {
  Wrapped w;
  return f(w);
}
static_assert(check() == 42);
int main() { return check(); }
