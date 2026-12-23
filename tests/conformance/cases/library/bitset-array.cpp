/* cf-test
purpose = "Parse a counted sequence without reading past the supplied array."
clauses = ["bitset.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <bitset>
int main() {
  const char c[4] = {'b', 'a', 'b', 'a'};
  std::bitset<7> bits(c, 4, 'a', 'b');
  return bits.to_string() == "0001010" && bits.to_ulong() == 10 ? 42 : 1;
}
