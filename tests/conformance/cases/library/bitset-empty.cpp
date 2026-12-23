/* cf-test
purpose = "The empty bitset simultaneously satisfies all and none."
clauses = ["bitset.members","bitset.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <bitset>
int main() {
  std::bitset<0> b(123);
  b.set().flip().reset();
  return b.size() == 0 && b.count() == 0 && b.all() && !b.any() && b.none() &&
                 b.to_ulong() == 0 && (b << 1) == ~b
             ? 42
             : 1;
}
