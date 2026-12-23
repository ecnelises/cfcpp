/* cf-test
purpose = "Copy the base subobject from a braced derived expression."
clauses = ["over.ics.list","dcl.init.list"]
mode = "run"
result = 42
*/
struct A {
  int x, y;
};
struct D : A {
  int z;
};
int f(A a) { return a.x + a.y; }
int main() {
  D d{{20, 22}, 1};
  return f({d});
}
