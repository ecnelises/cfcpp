/* cf-test
purpose = "Process a declaration attribute after a case label."
clauses = ["dcl.attr.indet", "basic.indet"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  switch (1) {
  case 1:
    [[indeterminate]] int n = 42;
    return n;
  }
  return 1;
}
