/* cf-test
purpose = "Array const-default-constructibility depends on the element type"
clauses = ["dcl.init"]
mode = "diagnose"
code = "E.init.const"
*/
struct X {
  int a;
};
int main() {
  const X values[3]; // cf-fail
}
