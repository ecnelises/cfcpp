/* cf-test
purpose = "Refer to the same record by its tag and alias."
clauses = ["dcl.typedef"]
mode = "run"
result = 42
*/
using A = struct B {
  int x;
};
int main() {
  B b{42};
  A a = b;
  return a.x;
}
