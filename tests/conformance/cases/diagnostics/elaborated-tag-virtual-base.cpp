/* cf-test
purpose = "Account for access and virtual specifiers in a base list."
clauses = ["class.member.lookup"]
mode = "diagnose"
code = "E.lookup.type"
*/
struct B {
  struct S {};
};
template<class T> struct A : public virtual B {
  struct S *s;
};
S *p; // cf-fail
int main() { return 42; }
