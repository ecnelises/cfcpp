/* cf-test
purpose = "A second empty field can use a lower address than an earlier corresponding field of its type."
clauses = ["meta.member", "dcl.attr.nouniqueaddr"]
mode = "run"
result = 42
*/
#include <type_traits>
struct E {};
struct A {
  int n;
  E good;
  long stop;
  [[no_unique_address]] E bad;
};
struct B {
  int n;
  E good;
  float stop;
  [[no_unique_address]] E bad;
};
int main() {
  return (std::is_corresponding_member(&A::good, &B::good) &&
          !std::is_corresponding_member(&A::bad, &B::bad))
             ? 42
             : 1;
}
