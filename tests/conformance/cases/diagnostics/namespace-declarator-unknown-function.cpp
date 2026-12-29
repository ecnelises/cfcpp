/* cf-test
purpose = "Reject an unknown namespace in a function definition."
clauses = ["dcl.meaning"]
mode = "diagnose"
code = "E.namespace.definition"
*/
int Missing::f() { // cf-fail
  return 42;
}
int main() { return 42; }
