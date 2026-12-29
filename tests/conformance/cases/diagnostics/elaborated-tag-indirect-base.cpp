/* cf-test
purpose = "Include indirect base classes in the search."
clauses = ["class.member.lookup"]
mode = "diagnose"
code = "E.lookup.type"
*/
struct B {
  struct S {};
};
struct C : B {};
template<class T> struct A : C {
  struct S *s;
};
S *p; // cf-fail
int main() { return 42; }
