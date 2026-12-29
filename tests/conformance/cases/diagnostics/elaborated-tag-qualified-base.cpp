/* cf-test
purpose = "Search a qualified non-dependent base."
clauses = ["class.member.lookup"]
mode = "diagnose"
code = "E.lookup.type"
*/
namespace N {
struct B {
  struct S {};
};
} // namespace N
template<class T> struct A : N::B {
  struct S *s;
};
S *p; // cf-fail
int main() { return 42; }
