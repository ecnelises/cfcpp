/* cf-test
purpose = "In C++26 a return statement cannot bind a returned reference to a temporary (P2748R5)."
clauses = ["stmt.return"]
[cxx20]
mode = "accept"
[cxx23]
mode = "accept"
[cxx26]
mode = "diagnose"
code = "E.return.temporary"
*/
const int &f() {
  return 42; // cf-fail
}
int main() { return 0; }
