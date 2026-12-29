/* cf-test
purpose = "Reject a value template parameter in place of a type."
clauses = ["temp.mem.class"]
mode = "diagnose"
code = "E.template.member"
*/
template<class T> struct X {
  struct S;
};
template<int U> struct X<U>::S { // cf-fail
  int n;
};
int main() { return 42; }
