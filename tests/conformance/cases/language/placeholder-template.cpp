/* cf-test
purpose = "Check independent declarations during instantiation."
clauses = ["basic.scope.scope", "temp.inst"]
mode = "run"
result = 42
years = [26]
*/
template <class T> constexpr int f(T x) {
  T _ = x;
  T _ = x;
  return x;
}
static_assert(f(42) == 42);
int main() { return f(42); }
