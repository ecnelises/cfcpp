/* cf-test
purpose = "Create an unnamed union type inside a block alias."
clauses = ["class.union.anon"]
mode = "run"
result = 42
*/
int main() {
  using A = union {
    int x;
    long y;
  };
  A a{42};
  return a.x;
}
