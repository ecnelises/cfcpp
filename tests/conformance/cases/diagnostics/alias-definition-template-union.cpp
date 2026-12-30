/* cf-test
purpose = "Reject a union definition on the right of an alias template."
clauses = ["dcl.typedef", "temp.alias"]
mode = "diagnose"
code = "E.alias.definition"
*/
template<class T> using A = union { // cf-fail
  T x;
  long y;
};
A<int> a;
int main() { return 42; }
