/* cf-test
purpose = "Default member initializers after the width can use equals or braces."
clauses = ["class.bit","class.mem"]
mode = "run"
result = 42
*/
struct S {
  unsigned size : 6 = 40;
  int x : 5 {2};
};
int main() {
  S s;
  return s.x + s.size;
}
