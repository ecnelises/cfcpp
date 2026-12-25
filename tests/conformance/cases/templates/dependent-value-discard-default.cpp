/* cf-test
purpose = "A bad omitted operand is checked even if the alias body discards all arguments."
clauses = ["temp.arg.nontype", "temp.param", "temp.alias", "temp.deduct.type"]
mode = "run"
result = 42
*/
template<int X, int Y = X * 2, int Z = 42 / Y> using Test = void;
template<int N, class = void> struct Check { static constexpr int value = 20; };
template<int N> struct Check<N, Test<N>> { static constexpr int value = 22; };
int main() { return Check<0>::value + Check<2>::value; }
