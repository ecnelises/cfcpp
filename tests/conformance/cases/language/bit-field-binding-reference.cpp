/* cf-test
purpose = "A reference structured binding updates the original bit-field."
clauses = ["class.bit","dcl.struct.bind"]
mode = "run"
result = 42
*/
struct X {
  unsigned n : 4, x : 6;
};
int main() {
  X a{2, 39};
  auto &[n, x] = a;
  ++x;
  return a.n + a.x;
}
