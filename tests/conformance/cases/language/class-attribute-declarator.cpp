/* cf-test
purpose = "Apply indeterminate to the local object defined with its class."
clauses = ["dcl.attr.indet", "class.pre"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  struct X {
    int i;
  } x [[indeterminate]];
  x.i = 42;
  return x.i;
}
