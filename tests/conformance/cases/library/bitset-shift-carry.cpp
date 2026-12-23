/* cf-test
purpose = "Carry bits in both directions across two word boundaries."
clauses = ["bitset.members"]
mode = "run"
result = 42
hosted = true
*/
#include <bitset>
int main() {
  std::bitset<130> b;
  b.set(0).set(1).set(63).set(65);
  auto a = b << 63;
  if (a.count() != 4 || !a.test(63) || !a.test(64) || !a.test(126) ||
      !a.test(128))
    return 1;
  return (a >> 63) == b && a != b ? 42 : 2;
}
