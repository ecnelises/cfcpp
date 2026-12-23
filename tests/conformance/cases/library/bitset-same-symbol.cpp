/* cf-test
purpose = "A shared digit represents zero when both symbols compare equal."
clauses = ["bitset.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <bitset>
int main() {
  std::bitset<3> b("aaa", 3, 'a', 'a');
  return b.none() ? 42 : 1;
}
