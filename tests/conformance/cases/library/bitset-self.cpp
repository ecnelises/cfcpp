/* cf-test
purpose = "Clear through self-xor then count all bits of a partial word."
clauses = ["bitset.members"]
mode = "run"
result = 42
hosted = true
*/
#include <bitset>
int main() {
  std::bitset<129> a;
  a.set();
  a ^= a;
  return a.none() && a.flip().all() && a.count() == 129 ? 42 : 1;
}
