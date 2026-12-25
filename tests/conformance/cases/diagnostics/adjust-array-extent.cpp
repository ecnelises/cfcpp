/* cf-test
purpose = "An erased outer bound without another deduction source cannot be deduced."
clauses = ["dcl.fct", "temp.deduct.type", "temp.deduct.call"]
mode = "diagnose"
code = "E.overload.none"
*/
template<int N> int read(int data[N]) { return N; }
int main() {
  int a[3]{};
  return read(a); // cf-fail
}
