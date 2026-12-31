/* cf-test
purpose = "Promote each operation and narrow back into the original short lvalue."
clauses = ["over.built", "over.match.oper", "class.conv.fct"]
mode = "run"
result = 42
*/
struct V {
  unsigned short n = 2;
  operator unsigned short &() { return n; }
};
int main() {
  V v;
  v <<= 4;
  v |= 12;
  v ^= 2;
  v &= 45;
  v %= 43;
  v >>= 1;
  v -= 1;
  v += 43;
  return v.n;
}
