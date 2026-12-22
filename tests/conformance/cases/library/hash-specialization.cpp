/* cf-test
purpose = "A program-defined type may enable its own hash specialization"
clauses = ["unord.hash"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
struct X {
  int x;
};
template <> struct std::hash<X> {
  std::size_t operator()(const X &v) const { return v.x; }
};
int main() { return std::hash<X>{}(X{42}); }
