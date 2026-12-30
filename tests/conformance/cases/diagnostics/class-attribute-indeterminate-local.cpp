/* cf-test
purpose = "Defining a class in a block does not give the class automatic storage duration."
clauses = ["dcl.attr.indet", "class.pre"]
mode = "diagnose"
code = "E.attribute.indeterminate"
years = [26]
*/
int f() {
  struct [[indeterminate]] A {}; // cf-fail
  return 42;
}
int main() { return 42; }
