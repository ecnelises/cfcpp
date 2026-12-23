/* cf-test
purpose = "Insert high digits first with no implicit separator."
clauses = ["bitset.operators"]
mode = "run"
result = 42
hosted = true
stdout = "101010\n"
*/
#include <bitset>
#include <iostream>
int main() {
  std::bitset<6> v(42);
  std::cout << v << '\n';
  return v.to_ulong();
}
