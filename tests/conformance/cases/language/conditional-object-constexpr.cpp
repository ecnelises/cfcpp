/* cf-test
purpose = "Materialization of a conditional object calls its constexpr copy."
clauses = ["expr.cond", "class.copy.ctor", "expr.const"]
mode = "run"
result = 42
*/
template <class T> struct V {
  T n;
  constexpr V(T v) : n(v) {}
  constexpr V(const V &x) : n(x.n + 1) {}
};
constexpr int check() {
  V<int> x(41);
  return (true ? x : V<int>(0)).n;
}
static_assert(check() == 42);
int main() { return check(); }
