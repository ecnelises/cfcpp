/* cf-test
purpose = "An invalid constant in a discarded alias argument removes only that specialization."
clauses = ["temp.arg.nontype", "temp.param", "temp.alias", "temp.deduct.type"]
mode = "run"
result = 42
*/
template<int> using Discard = void;
template<int N> using Test = Discard<42 / N>;
template<int N, class = void> struct Check { static constexpr int value = 20; };
template<int N> struct Check<N, Test<N>> { static constexpr int value = 22; };
int main() { return Check<0>::value + Check<2>::value; }
