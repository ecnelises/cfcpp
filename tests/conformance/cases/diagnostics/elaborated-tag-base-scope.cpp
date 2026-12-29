/* cf-test
purpose = "Finding a tag in the base does not introduce a namespace class."
clauses = ["class.member.lookup"]
mode = "diagnose"
code = "E.lookup.type"
*/
struct B {
  struct S {
    int x;
  };
};
struct A : B {
  struct S *p;
};
S *q; // cf-fail
int main() { return 42; }
