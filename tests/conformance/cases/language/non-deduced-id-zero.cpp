/* cf-test
purpose = "Allow the integer literal zero to convert to the substituted pointer type."
clauses = ["temp.deduct.call", "conv.ptr"]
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
template<class T> int f(T, Box<typename T::Item> *q) { return 42; }
int main() { return f(Host{}, 0); }
