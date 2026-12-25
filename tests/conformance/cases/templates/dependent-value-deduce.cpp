/* cf-test
purpose = "Let a deduced non-type parameter override its default before computing a later dependent argument."
clauses = ["temp.arg.nontype", "temp.param", "temp.deduct.call"]
mode = "run"
result = 42
*/
template<int N> struct Number {};
template<int N = 1, int M = N * 2> constexpr int twice(Number<N>) { return M; }
static_assert(twice(Number<21>{}) == 42);
int main() { return twice(Number<21>{}); }
