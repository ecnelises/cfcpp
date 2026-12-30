/* cf-test
purpose = "A later overlapping tag lies beyond the first incompatible field."
clauses = ["meta.member", "class.mem", "dcl.attr.nouniqueaddr"]
mode = "run"
result = 42
*/
#include <type_traits>
struct E {};
struct A {
  int n;
  long stop;
  [[no_unique_address]] E e;
};
struct B {
  int n;
  float stop;
  [[no_unique_address]] E e;
};
int main() {
  return (std::is_corresponding_member(&A::n, &B::n) &&
          !std::is_corresponding_member(&A::e, &B::e))
             ? 42
             : 1;
}
