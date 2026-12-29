/* cf-test
purpose = "A nested class declaration remains local to the template."
clauses = ["class.member.lookup"]
mode = "diagnose"
code = "E.lookup.type"
*/
template<class T> struct A {
  struct S;
  struct S *p;
};
S *q; // cf-fail
int main() { return 42; }
