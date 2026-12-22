/* cf-test
purpose = "The in-place type must be unchanged by decay"
clauses = ["func.wrap.copy.ctor"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
*/
#include <functional>
struct A {
  int operator()() const { return 1; }
};
int main() {
  std::copyable_function<int()> f(std::in_place_type<const A>); // cf-fail
}
