/* cf-test
purpose = "A later default member initializer can read an earlier field through this."
clauses = ["class.bit","class.mem"]
mode = "run"
result = 42
*/
struct S {
  unsigned x : 6 = 40;
  unsigned y : 6 = x + 2;
};
int main() {
  S s;
  return s.y;
}
