/* cf-test
purpose = "Read digits and allocate output in constant evaluation."
clauses = ["bitset.cons","bitset.members","expr.const"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = { __cpp_lib_constexpr_bitset = 202207 }
*/
#include <bitset>
constexpr bool trial() {
  std::bitset<8> b("101010");
  return b.to_string() == "00101010" && b.to_ulong() == 42;
}
static_assert(trial());
int main() { return trial() ? 42 : 1; }
