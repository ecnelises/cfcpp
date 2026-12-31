/* cf-test
purpose = "Recover a tag hidden by a function through elaborated lookup."
clauses = ["basic.lookup.elab", "dcl.type.elab"]
mode = "run"
result = 42
*/
int main() {
  struct S {};
  int S(int);
  struct S *p;
  return 42;
}
