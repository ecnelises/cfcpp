/* cf-test
purpose = "Reject a type definition before an abstract pointer declarator."
clauses = ["dcl.typedef", "temp.alias"]
mode = "diagnose"
code = "E.alias.definition"
*/
template<class T> using A = const struct B { // cf-fail
  T x;
} *;
int main() { return 42; }
