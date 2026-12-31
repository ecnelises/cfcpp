/* cf-test
purpose = "Reject a field type naming an ordinary class with the template prefix."
clauses = ["temp.names"]
mode = "diagnose"
code = "E.template"
*/
struct S {
  struct A {
    int x = 42;
  };
};
struct Outer {
  S::template A v; // cf-fail
};
int main() { return Outer{}.v.x; }
