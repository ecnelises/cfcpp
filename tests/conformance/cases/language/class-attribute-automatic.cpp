/* cf-test
purpose = "Accept indeterminate on the declarator of an automatic object of class type."
clauses = ["dcl.attr.indet", "class.pre"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  struct X {
    int i;
  };
  X x [[indeterminate]];
  x.i = 42;
  return x.i;
}
