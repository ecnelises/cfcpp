/* cf-test
purpose = "A type used in a constant argument containing sizeof and addition is non-deduced."
clauses = ["temp.deduct.type", "expr.sizeof"]
mode = "run"
result = 42
*/
struct Host {
  using Item = int;
  static constexpr int value = 2;
};
template<class T, int N = 2> struct Box {
  int n = 42;
};
template<class T> int f(T, Box<int, sizeof(T) + 1> *q) { return 42; }
int main() { return f(Host{}, nullptr); }
