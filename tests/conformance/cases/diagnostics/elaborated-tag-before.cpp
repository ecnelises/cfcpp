/* cf-test
purpose = "The new name cannot bind a member declared before its point of declaration."
clauses = ["dcl.type.elab", "temp.res"]
mode = "diagnose"
code = "E.lookup.type"
*/
template<class T> struct A {
  S *x; // cf-fail
  struct S *p;
};
A<int> a{};
int main() { return 42; }
