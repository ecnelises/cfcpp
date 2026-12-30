/* cf-test
purpose = "Reject an alias template defining a named class."
clauses = ["dcl.typedef", "temp.alias"]
mode = "diagnose"
code = "E.alias.definition"
*/
template<class T> using A = struct B { // cf-fail
  T x;
};
int main() { return 42; }
