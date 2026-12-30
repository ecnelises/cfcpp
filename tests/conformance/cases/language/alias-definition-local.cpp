/* cf-test
purpose = "Define an aggregate inside a block alias."
clauses = ["dcl.typedef", "class.local"]
mode = "run"
result = 42
*/
int main() {
  using A = struct {
    int x;
  };
  A a{42};
  return a.x;
}
