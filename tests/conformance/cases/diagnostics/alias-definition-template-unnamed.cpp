/* cf-test
purpose = "Reject an alias template defining an unnamed class."
clauses = ["dcl.typedef", "temp.alias"]
mode = "diagnose"
code = "E.alias.definition"
*/
template<class T> using A = struct { // cf-fail
  T x;
};
int main() { return 42; }
