/* cf-test
purpose = "Write, invert, test and flip individual bits through reference proxies."
clauses = ["template.bitset","bitset.members"]
mode = "run"
result = 42
hosted = true
*/
#include <bitset>
int main() {
  std::bitset<9> b;
  auto r = b[2];
  r = true;
  b[8] = r;
  b[6] = ~r;
  r.flip();
  return b.count() == 1 && b.test(8) && !b.test(2) ? 42 : 1;
}
