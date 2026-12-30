/* cf-test
purpose = "An inherited list constructor cannot displace a deleted implicit default."
clauses = ["class.default.ctor", "over.match.list"]
mode = "diagnose"
code = "E.ctor.deleted"
*/
#include <initializer_list>
struct B {
  int n;
  B(std::initializer_list<int>) : n(42) {}
};
struct D : B {
  using B::B;
};
int main() {
  D d{}; // cf-fail
  return d.n;
}
