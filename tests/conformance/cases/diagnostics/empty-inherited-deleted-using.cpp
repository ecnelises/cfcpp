/* cf-test
purpose = "A derived constructor of another arity cannot restore a deleted base default."
clauses = ["class.default.ctor", "class.inhctor.init"]
mode = "diagnose"
code = "E.ctor.deleted"
*/
#include <initializer_list>
struct B {
  int n = 42;
  B() = delete;
  B(std::initializer_list<int>) : n(42) {}
};
struct D : B {
  D(int, int);
  using B::B;
};
int main() {
  D d{}; // cf-fail
  return d.n;
}
