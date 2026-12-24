/* cf-test
purpose = "Treat a comparison or shift after a converted identifier as an expression even after a template-id."
clauses = ["dcl.ambig.res", "dcl.init", "expr.type.conv"]
mode = "run"
result = 42
*/
template <class T> struct Wrap {
  T value;
  explicit Wrap(T x) : value(x) {}
  constexpr operator T() const { return value; }
};
struct Pair {
  bool first;
  int second;
  Pair(bool a, int b) : first(a), second(b) {}
};
int main() {
  int n = 21;
  Pair x(Wrap<int>(n) < 22, int(n) << 1);
  return x.first ? x.second : 1;
}
