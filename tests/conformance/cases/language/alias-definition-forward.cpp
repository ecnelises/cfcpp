/* cf-test
purpose = "Complete a forward-declared record as part of the alias."
clauses = ["dcl.typedef"]
mode = "run"
result = 42
*/
struct B;
using A = struct B {
  int x;
};
int main() {
  B b{42};
  A a = b;
  return a.x;
}
