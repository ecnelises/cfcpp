/* cf-test
purpose = "Introduce a function typedef in a block."
clauses = ["dcl.typedef"]
mode = "run"
result = 42
*/
int plus(int n) { return n + 2; }
int main() {
  typedef int Op(int);
  Op *p = &plus;
  return p(40);
}
