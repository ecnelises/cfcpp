/* cf-test
purpose = "Permit an equivalent typedef after a type alias."
clauses = ["basic.scope.block", "dcl.typedef"]
mode = "run"
result = 42
*/
int main() {
  using F = int;
  typedef int F;
  return 42;
}
