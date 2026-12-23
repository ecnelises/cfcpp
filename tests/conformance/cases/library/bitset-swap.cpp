/* cf-test
purpose = "Swap proxy pairs and bool lvalues through ADL and write through a const proxy."
clauses = ["template.bitset.general"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <bitset>
int main() {
  std::bitset<4> b(2);
  bool x = false;
  swap(b[0], b[1]);
  swap(x, b[0]);
  swap(b[3], x);
  const auto r = b[1];
  r = true;
  return b.to_ulong() == 10 && !x ? 42 : 1;
}
