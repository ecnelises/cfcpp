/* cf-test
purpose = "Require completeness for sizeof on the nested class."
clauses = ["temp.inst"]
mode = "diagnose"
code = "E.sema"
*/
template<class T> struct X {
  struct S;
};
int main() { return sizeof(X<int>::S); } // cf-fail
