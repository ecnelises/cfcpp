/* cf-test
purpose = "An exception from a user-defined alternative hash can propagate to the caller"
clauses = ["variant.hash"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
#include <variant>
struct X {
  int v;
};
template <> struct std::hash<X> {
  std::size_t operator()(const X &x) const { throw x.v; }
};
int main() {
  using V = std::variant<int, X>;
  try {
    std::hash<V>{}(V{X{42}});
  } catch (int i) {
    return i;
  }
  return 1;
}
