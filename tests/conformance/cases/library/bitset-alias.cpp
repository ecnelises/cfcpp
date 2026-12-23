/* cf-test
purpose = "Copying a bit reference keeps the original designation."
clauses = ["template.bitset"]
mode = "run"
result = 42
hosted = true
*/
#include <bitset>
int main() {
  std::bitset<67> a(1);
  std::bitset<67>::reference r = a[0];
  auto q = r;
  q.flip();
  q = a[66] = true;
  return a.test(66) && r && a.count() == 2 ? 42 : 1;
}
