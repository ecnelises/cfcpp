/* cf-test
purpose = "Qualify the type of an unnamed aggregate."
clauses = ["dcl.typedef", "dcl.type.cv"]
mode = "run"
result = 42
*/
using A = const struct {
  int x;
};
int main() {
  A a{42};
  return a.x;
}
