/* cf-test
purpose = "Lookup in a fixed base prevents an extra namespace declaration."
clauses = ["class.member.lookup"]
mode = "diagnose"
code = "E.lookup.type"
*/
struct B {
  struct S {
    int n;
  };
};
template<class T> struct A : B {
  struct S *p;
};
S *q; // cf-fail
int main() { return 42; }
