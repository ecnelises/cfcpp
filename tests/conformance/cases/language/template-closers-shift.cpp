/* cf-test
purpose = "Parenthesized right shifts are integral arguments inside nested lists."
clauses = ["temp.names","temp.arg.nontype"]
mode = "run"
result = 42
*/
template <class T, int N> struct Pair {
  static constexpr int n = N;
};
using P = Pair<Pair<int, (40 >> 1)>, (84 >> 1)>;
int main() { return P::n; }
