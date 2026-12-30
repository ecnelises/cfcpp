/* cf-test
purpose = "Select between two equal-type empty fields at runtime after a mismatch in the sequence."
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
  [[no_unique_address]] E extra;
};
struct B {
  int n;
  E good;
  float stop;
  [[no_unique_address]] E extra;
};
bool q(E A::*x, E B::*y) { return std::is_corresponding_member(x, y); }
int main() {
  return (q(&A::good, &B::good) && !q(&A::extra, &B::extra) &&
          !q(&A::extra, &B::good))
             ? 42
             : 1;
}
