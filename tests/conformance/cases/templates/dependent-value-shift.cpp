/* cf-test
purpose = "Reject an invalid shift in a discarded alias argument without losing the next candidate."
clauses = ["temp.arg.nontype", "temp.param", "temp.alias", "temp.deduct.type", "expr.shift"]
mode = "run"
result = 42
*/
template<int> using Void = void;
template<int N> using Bit = Void<(1 << N)>;
template<int N, class = void> struct Check { static constexpr int n = 20; };
template<int N> struct Check<N, Bit<N>> { static constexpr int n = 22; };
int main() { return Check<-1>::n + Check<0>::n; }
