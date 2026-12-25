/* cf-test
purpose = "Keep unary operators, shifts and bitwise operations at their written precedence."
clauses = ["temp.arg.nontype", "temp.param", "expr.shift"]
mode = "run"
result = 42
*/
template<int N, int A = ~(~N), int B = ((A & 31) << 1) | (A ^ N)>
struct Bits { static constexpr int value = B; };
static_assert(Bits<53>::value == 42);
int main() { return Bits<53>::value; }
