/* cf-test
purpose = "Use a leading attribute in the initializer of an iteration statement."
clauses = ["dcl.attr.indet", "basic.indet"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  for ([[indeterminate]] int n = 42; n > 0; --n)
    return n;
  return 1;
}
