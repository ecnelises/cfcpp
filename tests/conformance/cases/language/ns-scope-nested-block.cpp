/* cf-test
purpose = "A block using-directive exposes a nested namespace in a template body."
clauses = ["namespace.udir", "basic.lookup.qual"]
mode = "run"
result = 42
*/
namespace numeric::limits {
template <class T> constexpr T initial() { return 42; }
} // namespace numeric::limits
template <class T> constexpr T f() {
  using namespace numeric;
  return limits::initial<T>();
}
static_assert(f<int>() == 42);
int main() { return f<long>(); }
