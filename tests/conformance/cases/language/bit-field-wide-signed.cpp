/* cf-test
purpose = "Sign extension works for adjacent signed widths of one and sixty-three bits."
clauses = ["class.bit"]
mode = "run"
result = 42
*/
struct X {
  long long a : 1, b : 63;
};
int main() {
  X x{-1, -43};
  return x.a - x.b;
}
