/* cf-test
purpose = "A structured binding by value can designate a bit-field."
clauses = ["class.bit","dcl.struct.bind"]
mode = "run"
result = 42
*/
struct S {
  unsigned x : 6;
};
int main() {
  S s{42};
  auto [n] = s;
  return n;
}
