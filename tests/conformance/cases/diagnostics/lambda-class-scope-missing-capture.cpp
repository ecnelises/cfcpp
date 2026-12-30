/* cf-test
purpose = "Reject access to an instance member from a captureless lambda."
clauses = ["class.base.init"]
mode = "diagnose"
code = "E.sema"
*/
struct X {
  int n = 42;
  int result = [] { return n; }(); // cf-fail
};
int main() {
  X x;
  return x.result;
}
