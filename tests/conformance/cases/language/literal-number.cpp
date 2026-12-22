/* cf-test
purpose = "Integer and floating literal operators receive unsigned long long and long double respectively."
clauses = ["lex.ext","over.literal"]
mode = "run"
result = 42
*/
constexpr int operator""_double(unsigned long long x) { return 2*x; }
constexpr int operator""_half(long double x) { return static_cast<int>(x/2); }
static_assert(0x10_double==32);
int main() { return 11_double + 4.0e1_half; }
