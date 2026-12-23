/* cf-test
purpose = "Use the first N digits of a selected substring and map the alphabet."
clauses = ["bitset.cons","bitset.members"]
mode = "run"
result = 42
hosted = true
*/
#include <bitset>
int main() {
  std::string s = "*-XX-X-";
  std::bitset<3> b(s, 1, 5, '-', 'X');
  return b.to_string('o', 'i') == "oii" && b.to_ulong() == 3 ? 42 : 1;
}
