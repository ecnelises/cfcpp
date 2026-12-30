/* cf-test
purpose = "Convert zero after substituting a constant argument with a type operand."
clauses = ["temp.deduct.type", "conv.ptr"]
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
int main() { return f(Host{}, 0); }
