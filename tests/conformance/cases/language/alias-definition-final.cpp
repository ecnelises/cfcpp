/* cf-test
purpose = "Accept a named final class in a type alias."
clauses = ["dcl.typedef", "class.pre"]
mode = "run"
result = 42
*/
using A = struct B final {
  int x;
};
int main() {
  A a{42};
  return a.x;
}
