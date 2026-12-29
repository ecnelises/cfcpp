/* cf-test
purpose = "Do not create a namespace tag when an enclosing class has one."
clauses = ["class.member.lookup"]
mode = "diagnose"
code = "E.lookup.type"
*/
template<class T> struct A {
  struct S {
    int n;
  };
  struct B {
    struct S *p;
  };
};
S *q; // cf-fail
int main() { return 42; }
