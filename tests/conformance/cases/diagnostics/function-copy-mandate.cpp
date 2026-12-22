/* cf-test
purpose = "A target of copyable_function must be copy constructible"
clauses = ["func.wrap.copy.ctor"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
*/
#include <functional>
struct A {
  A() = default;
  A(const A &) = delete;
  A(A &&) = default;
  int operator()() { return 0; }
};
int main() {
  std::copyable_function<int()> f = A{}; // cf-fail
}
