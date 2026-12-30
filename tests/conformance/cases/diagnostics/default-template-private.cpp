/* cf-test
purpose = "An inaccessible default constructor template still blocks list fallback."
clauses = ["over.match.list", "class.default.ctor"]
mode = "diagnose"
code = "E.member.access"
*/
#include <initializer_list>
struct B {
  int n = 42;

private:
  template<class T = int> B() : n(42) {}

public:
  B(std::initializer_list<int>) : n(1) {}
};
struct D : B {
  using B::B;
};
struct E : B {
  using B::B;
  E(int, int);
};
struct C {
  B b;
};
int main() {
  B b{}; // cf-fail
  return b.n;
}
