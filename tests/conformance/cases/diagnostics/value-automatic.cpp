/* cf-test
purpose = "An automatic object cannot be the referent of a template parameter"
clauses = ["temp.param","temp.arg.nontype"]
mode = "diagnose"
code = "E.constexpr"
*/
template <auto &p> int read() { return p; }
int main() {
  int x = 2;
  return read<x>(); // cf-fail
}
