/* cf-test
purpose = "A nonempty union with no default member initializer cannot be default-initialized as const"
clauses = ["dcl.init"]
mode = "diagnose"
code = "E.init.const"
*/
union U {
  int a;
  double b;
};
int main() {
  const U obj; // cf-fail
}
