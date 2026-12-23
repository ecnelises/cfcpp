/* cf-test
purpose = "Mutable bit-field updates preserve both adjacent immutable fields."
clauses = ["dcl.type.cv","class.bit"]
mode = "run"
result = 42
*/
struct Bits {
  unsigned x : 3;
  mutable unsigned y : 5;
  unsigned z : 3;
};
int main() {
  const Bits a{4, 3, 7};
  a.y += 28;
  return a.x + a.y + a.z;
}
