/* cf-test
purpose = "Ignore a bool member result and call an ADL size customization"
clauses = ["range.prim.size"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
struct X {
  bool size() { return true; }
  friend int size(X &) { return 42; }
};
int main() {
  X x;
  return std::ranges::size(x);
}
