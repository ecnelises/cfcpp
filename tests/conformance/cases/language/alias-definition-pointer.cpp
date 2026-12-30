/* cf-test
purpose = "Apply an abstract pointer declarator to a class definition."
clauses = ["dcl.typedef", "dcl.ptr"]
mode = "run"
result = 42
*/
using P = struct A {
  int x;
} *;
int main() {
  A a{42};
  P p = &a;
  return p->x;
}
