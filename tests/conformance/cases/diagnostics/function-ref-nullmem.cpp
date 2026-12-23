/* cf-test
purpose = "The constant pointer to data member must be non-null"
clauses = ["func.wrap.ref.ctor"]
mode = "diagnose"
years = [26]
code = "E.static_assert"
*/
#include <functional>
struct X {
  int n;
};
using M = int X::*;
int main() {
  X x{42};
  std::function_ref<int()> f(std::cw<M{}>, x); // cf-fail
  return 1;
}
