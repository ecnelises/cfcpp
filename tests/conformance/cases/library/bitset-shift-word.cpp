/* cf-test
purpose = "Move whole words while leaving the top partial word trimmed."
clauses = ["bitset.members"]
mode = "run"
result = 42
hosted = true
*/
#include <bitset>
int main() {
  std::bitset<129> b(7);
  b.set(63).set(64).set(128);
  auto a = b << 64;
  return a.count() == 5 && a.test(64) && a.test(127) && a.test(128) &&
                 (a >> 64) == (b >> 0).reset(128)
             ? 42
             : 1;
}
