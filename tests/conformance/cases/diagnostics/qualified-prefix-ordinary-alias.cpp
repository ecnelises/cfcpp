/* cf-test
purpose = "Reject an alias for a non-template class written with the template prefix."
clauses = ["temp.names"]
mode = "diagnose"
code = "E.template"
*/
struct S {
  struct A {
    int x = 42;
  };
};
using U = S::template A; // cf-fail
int main() { return U{}.x; }
