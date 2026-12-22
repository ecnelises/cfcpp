/* cf-test
purpose = "A lambda containing a capture cannot serve as a structural argument"
clauses = ["temp.param","temp.arg.nontype"]
mode = "diagnose"
code = "E.template.structural"
*/
template <auto f> int call() { return f(); }
int main() {
  int n = 2;
  return call<[n] { return n; }>(); // cf-fail
}
