/* cf-test
purpose = "Permit mutable writes after dynamic initialization of a static const object."
clauses = ["basic.start.dynamic","dcl.stc"]
mode = "run"
result = 42
*/
int y = 40;
struct X {
  int n;
  mutable int x;
  X() : n(y), x(0) {}
};
const X x;
int main() {
  x.x = 2;
  return x.n + x.x;
}
