/* cf-test
purpose = "Discard a trailing return type that attempts a deleted copy."
clauses = ["expr.type.conv", "dcl.type.auto.deduct"]
mode = "run"
result = 42
years = [23, 26]
*/
template <class T> auto f(T &t) -> decltype(auto(t)) { return auto(t); }
template <class U>
concept Good = requires(U &u) { f(u); };
struct C {
  C(const C &) = delete;
};
static_assert(!Good<C>);
int main() {
  int i = 42;
  return f(i);
}
