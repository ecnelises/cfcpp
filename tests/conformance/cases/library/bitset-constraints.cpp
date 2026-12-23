/* cf-test
purpose = "Constrain the pointer constructor on the character type."
clauses = ["bitset.cons"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <bitset>
struct NotTrivial {
  NotTrivial() {};
};
static_assert(!std::is_constructible_v<std::bitset<4>, const NotTrivial *>);
int main() { return 42; }
