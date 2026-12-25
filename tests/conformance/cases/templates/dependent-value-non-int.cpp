/* cf-test
purpose = "Unsigned arithmetic, suffixes and octal literals still use their own conversion and parsing rules."
clauses = ["temp.arg.nontype", "temp.param", "temp.alias", "lex.icon"]
mode = "run"
result = 42
*/
template<unsigned N, unsigned M = N * 2u> struct Value { static constexpr int n = M; };
template<int K = 010> using Other = Value<K + 13>;
int main() { return Other<>::n; }
