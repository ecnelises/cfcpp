/* cf-test
purpose = "Apply explicit integer expressions to a final constant parameter pack, including the empty sequence."
clauses = ["temp.arg.nontype", "temp.param", "temp.alias", "temp.variadic"]
mode = "run"
result = 42
*/
template<int... Ns> struct Add { static constexpr int value = (0 + ... + Ns); };
template<int N> using Pair = Add<N - 1, N + 1>;
template<int N> using Empty = Add<>;
int main() { return Pair<21>::value + Empty<42>::value; }
