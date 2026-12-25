/* cf-test
purpose = "Apply defaults in parameter order and preserve arithmetic precedence with a prior binding used more than once."
clauses = ["temp.arg.nontype", "temp.param", "temp.inst"]
mode = "run"
result = 42
*/
template<int N, int A = N + 2 * 3, int B = (A - 1) * 2>
struct Row { static constexpr int value = B; };
static_assert(Row<16>::value == 42);
static_assert(Row<16, 1>::value == 0);
int main() { return Row<16>::value; }
