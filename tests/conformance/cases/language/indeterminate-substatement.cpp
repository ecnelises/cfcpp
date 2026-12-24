/* cf-test
purpose = "Accept a declaration attribute in a controlled substatement."
clauses = ["dcl.attr.indet", "basic.indet"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  int n = 2;
  if (true) [[indeterminate]]
    int v = (n = 42);
  return n;
}
