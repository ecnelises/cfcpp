/* cf-test
purpose = "make_any constructs an explicitly constructible class"
clauses = ["any.nonmembers"]
mode = "run"
result = 42
hosted = true
*/
#include <any>
struct X {
  int n;
  explicit X(int k) : n(k) {}
};
int main() {
  auto a = std::make_any<X>(42);
  return std::any_cast<X>(&a)->n;
}
