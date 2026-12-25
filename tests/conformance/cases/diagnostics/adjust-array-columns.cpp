/* cf-test
purpose = "The inner dimension of a row must match an explicit column count."
clauses = ["dcl.fct", "temp.deduct.type", "temp.deduct.call"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class T> int read(T row[][2]) { return 42; }
int main() {
  int a[1][3]{};
  return read(a); // cf-fail
}
