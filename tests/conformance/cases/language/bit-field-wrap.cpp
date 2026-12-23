/* cf-test
purpose = "Unsigned field increment truncates to the declared width."
clauses = ["class.bit","expr.pre.incr"]
mode = "run"
result = 42
*/
struct S {
  unsigned x : 3;
  unsigned y : 6;
};
int main() {
  S s{7, 42};
  ++s.x;
  return s.x + s.y;
}
