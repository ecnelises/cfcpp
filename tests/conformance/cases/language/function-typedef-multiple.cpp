/* cf-test
purpose = "Use an earlier typedef in later declarators of the same declaration."
clauses = ["dcl.typedef"]
mode = "run"
result = 42
*/
typedef int U, Op(U), (*Ptr)(U);
int plus(int n) { return n + 2; }
int main() {
  Op *p = &plus;
  Ptr r = p;
  return r(40);
}
