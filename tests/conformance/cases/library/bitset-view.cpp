/* cf-test
purpose = "Read a selected range of a string_view into a bitset."
clauses = ["bitset.cons"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <bitset>
int main() {
  std::string_view v = "x10110#";
  std::bitset<6> b(v, 1, 5);
  return b.to_string() == "010110" ? 42 : 1;
}
