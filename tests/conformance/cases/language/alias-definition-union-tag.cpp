/* cf-test
purpose = "Use the tag and alias of a named union."
clauses = ["class.union.anon", "class.union"]
mode = "run"
result = 42
*/
using A = union B {
  int x;
  long y;
};
int main() {
  A a{42};
  B b = a;
  return b.x;
}
