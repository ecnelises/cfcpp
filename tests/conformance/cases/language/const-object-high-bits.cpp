/* cf-test
purpose = "An update can target a mutable field in the highest bits of its storage unit."
clauses = ["dcl.type.cv","class.bit"]
mode = "run"
result = 42
*/
struct Bits {
  unsigned y : 27;
  mutable unsigned z : 5;
};
int main() {
  const Bits a{13, 0};
  a.z = 29;
  return a.y + a.z;
}
