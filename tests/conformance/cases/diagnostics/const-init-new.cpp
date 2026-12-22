/* cf-test
purpose = "A new-expression requesting default-initialization also checks const subobjects"
clauses = ["dcl.init","expr.new"]
mode = "diagnose"
code = "E.init.const"
*/
struct X {
  int i;
};
int main() {
  auto p = new const X; // cf-fail
}
