/* cf-test
purpose = "Keep the low bits during constant initialization from an integer."
clauses = ["bitset.cons","bitset.members"]
mode = "run"
result = 42
hosted = true
*/
#include <bitset>
constexpr std::bitset<5> bits(74);
static_assert(bits.size() == 5 && bits[1] && !bits[0] && bits[3]);
int main() { return bits.to_ulong() + 32; }
