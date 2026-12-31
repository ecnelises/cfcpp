/* cf-test
purpose = "Diagnose a missing call after resolving an absolute base alias."
clauses = ["class.member.lookup"]
mode = "diagnose"
code = "E.lookup.name"
*/
struct B {
  static int other(int i) { return i; }
};
namespace N {
using C = B;
}
template<class T> struct A : ::N::C {
  int f() { return get(42); } // cf-fail
};
int main() { return 42; }
