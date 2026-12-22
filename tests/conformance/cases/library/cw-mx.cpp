/* cf-test
purpose = "The wrapped data member pointer can be applied to an lvalue"
clauses = ["const.wrap.class"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <utility>
struct S {
  int n;
};
int main() {
  S s{42};
  return s.*std::cw<&S::n>.value;
}
