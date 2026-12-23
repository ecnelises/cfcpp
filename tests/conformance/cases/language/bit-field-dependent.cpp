/* cf-test
purpose = "A bit-field width can depend on an integral template argument."
clauses = ["class.bit","temp.param"]
mode = "run"
result = 42
*/
template <unsigned N> struct Bits {
  unsigned x : N;
};
int main() {
  Bits<6> s{42};
  return s.x;
}
