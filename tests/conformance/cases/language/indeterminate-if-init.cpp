/* cf-test
purpose = "Process the declaration attribute on a selection initializer."
clauses = ["dcl.attr.indet", "basic.indet"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  if ([[indeterminate]] int n = 42; n)
    return n;
  return 1;
}
