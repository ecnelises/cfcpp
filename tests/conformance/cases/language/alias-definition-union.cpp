/* cf-test
purpose = "Construct an object of an unnamed union type."
clauses = ["class.union.anon", "class.union"]
mode = "run"
result = 42
*/
using A = union {
  int x;
  long y;
};
int main() {
  A a{42};
  return a.x;
}
