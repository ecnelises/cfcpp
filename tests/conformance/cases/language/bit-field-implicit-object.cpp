/* cf-test
purpose = "Unqualified bit-field names inside a const member function access the implicit object."
clauses = ["class.bit","expr.prim.id"]
mode = "run"
result = 42
*/
struct Flags {
  int x : 5;
  unsigned y : 6;
  int f() const { return y + x; }
};
int main() {
  Flags s{2, 40};
  return s.f();
}
