/* cf-test
purpose = "An annotated variable can still be explicitly initialized."
clauses = ["dcl.attr.indet", "basic.indet"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  int x [[indeterminate]] = 42;
  return x;
}
