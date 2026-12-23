/* cf-test
purpose = "Equal bitsets have equal hashes after a sequence of edits."
clauses = ["bitset.hash"]
mode = "run"
result = 42
hosted = true
*/
#include <bitset>
int main() {
  std::bitset<70> b(42);
  b.set(66);
  auto a = b;
  a.flip(63).flip(63);
  std::hash<std::bitset<70>> h;
  return a == b && h(a) == h(b) ? 42 : 1;
}
