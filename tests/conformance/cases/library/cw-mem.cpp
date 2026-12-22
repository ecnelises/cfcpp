/* cf-test
purpose = "Invocation with a data member pointer preserves the lvalue result"
clauses = ["const.wrap.class"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <utility>
struct X {
  int n;
};
int main() {
  X x{41};
  ++std::cw<&X::n>(x);
  return x.n;
}
