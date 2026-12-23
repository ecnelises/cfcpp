/* cf-test
purpose = "Mutate a proxy and shift words during constant evaluation."
clauses = ["bitset.members","expr.const"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = { __cpp_lib_constexpr_bitset = 202207 }
*/
#include <bitset>
constexpr int test() {
  std::bitset<67> b(2);
  b[3] = true;
  b.flip(6);
  b <<= 60;
  return (b >> 60).to_ulong() - 32;
}
static_assert(test() == 42);
int main() { return test(); }
