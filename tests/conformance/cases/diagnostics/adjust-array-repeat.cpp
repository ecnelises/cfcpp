/* cf-test
purpose = "Repeated retained array bounds have to agree."
clauses = ["dcl.fct", "temp.deduct.type", "temp.deduct.call"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class T, int N> int read(T row[][N][N]) { return N; }
int main() {
  int a[1][2][3]{};
  return read(a); // cf-fail
}
