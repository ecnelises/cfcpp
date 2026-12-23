/* cf-test
purpose = "Access a member using the retained arrow operator"
clauses = ["depr.move.iter.elem"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
struct A {
  int i;
};
int main() {
  A a[] = {{42}};
  std::move_iterator x(a);
  return x->i;
}
