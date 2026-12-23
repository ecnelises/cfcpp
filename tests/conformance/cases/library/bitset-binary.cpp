/* cf-test
purpose = "Combine two multiword sequences without mutating either operand."
clauses = ["bitset.operators","bitset.members"]
mode = "run"
result = 42
hosted = true
*/
#include <bitset>
int main() {
  std::bitset<75> a(15), b(60);
  a.set(74);
  b.set(74);
  auto c = a & b;
  auto d = a | b;
  auto e = a ^ b;
  return c.count() == 3 && d.count() == 7 && e.count() == 4 &&
                 e.to_ulong() == 51 && ~c == (~a | ~b)
             ? 42
             : 1;
}
