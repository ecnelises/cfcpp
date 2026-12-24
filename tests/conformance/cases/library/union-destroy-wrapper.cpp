/* cf-test
purpose = "Reconstruct an enclosing aggregate with only an inactive union member"
clauses = ["specialized.destroy", "basic.life", "class.union"]
mode = "run"
result = 42
*/
#include <memory>
struct X {
  int n;
};
union U {
  X x;
  int i;
};
struct Y {
  U u;
};
int main() {
  Y y{U{X{42}}};
  std::destroy_at(&y.u.x);
  std::destroy_at(&y);
  std::construct_at(&y, Y{U{X{42}}});
  return y.u.x.n;
}
