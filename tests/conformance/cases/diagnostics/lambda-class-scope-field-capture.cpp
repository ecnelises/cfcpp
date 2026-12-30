/* cf-test
purpose = "Reject a simple capture naming a data member."
clauses = ["class.base.init"]
mode = "diagnose"
code = "E.lambda.capture"
*/
struct X {
  int n = 42;
  int result = [&n] { return n; }(); // cf-fail
};
int main() {
  X x;
  return x.result;
}
