/* cf-test
purpose = "A tag introduced in a function body has block scope."
clauses = ["dcl.type.elab"]
mode = "diagnose"
code = "E.lookup.type"
*/
template<class T> void f() {
  struct S *p = nullptr;
}
S *q; // cf-fail
int main() { return 42; }
