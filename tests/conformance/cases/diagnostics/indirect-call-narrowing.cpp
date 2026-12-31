/* cf-test
purpose = "A braced argument to a function pointer must obey list-initialization narrowing rules."
clauses = ["expr.call", "dcl.init.list"]
mode = "diagnose"
code = "E.init.narrowing"
*/
int take(int);
int main() {
  int (*p)(int) = take;
  return p({40.5}); // cf-fail
}
