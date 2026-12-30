/* cf-test
purpose = "Bind an lvalue reference through a tag defined in the alias."
clauses = ["dcl.typedef", "dcl.ref"]
mode = "run"
result = 42
*/
using R = struct A {
  int x;
} &;
int main() {
  A a{42};
  R r = a;
  return r.x;
}
