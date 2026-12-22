/* cf-test
purpose = "An exception from assigning an active alternative does not change the index"
clauses = ["variant.assign","variant.status"]
mode = "run"
result = 42
hosted = true
*/
#include <variant>
struct X {
  int n;
  X(int n) : n(n) {}
  X(const X &) = default;
  X &operator=(const X &x) {
    n = x.n;
    throw 42;
  }
};
int main() {
  std::variant<X, long> a(std::in_place_index<0>, 0),
      b(std::in_place_index<0>, 42);
  try {
    a = b;
  } catch (int) {
    return std::get<X>(a).n;
  }
  return 1;
}
