/* cf-test
purpose = "A static mutable bit-field can be written without changing its neighbors."
clauses = ["dcl.type.cv","class.bit"]
mode = "run"
result = 42
*/
struct Bits {
  unsigned x : 3;
  mutable unsigned y : 5;
  unsigned z : 3;
};
const Bits a{4, 3, 7};
int main() {
  a.y += 28;
  return a.x + a.y + a.z;
}
