/* cf-test
purpose = "An inaccessible inherited default suppresses a competing derived constructor template."
clauses = ["over.match.list", "class.inhctor.init"]
mode = "diagnose"
code = "E.ctor.deleted"
*/
#include <initializer_list>
struct B {
  int n = 42;

private:
  B() = default;

public:
  B(std::initializer_list<int>) : n(1) {}
};
struct D : B {
  using B::B;
  template<class T = int> D() : B({1}) { n = 2; }
};
int main() {
  D d{}; // cf-fail
  return d.n;
}
