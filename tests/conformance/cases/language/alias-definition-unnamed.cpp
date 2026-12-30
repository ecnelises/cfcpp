/* cf-test
purpose = "Use an unnamed aggregate defined on the right of a type alias."
clauses = ["dcl.typedef", "dcl.name"]
mode = "run"
result = 42
*/
using A = struct {
  int x;
};
int main() {
  A a{42};
  return a.x;
}
