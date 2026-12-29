/* cf-test
purpose = "An unqualified non-static data member cannot supply the array extent."
clauses = ["temp.inst", "dcl.array"]
mode = "diagnose"
code = "E.sema"
*/
template<class T> struct X {
  T v;
  int a[v]; // cf-fail
};
int main() { return sizeof(X<int>); }
