/* cf-test
purpose = "Recognize an expression inside parentheses as non-deduced."
clauses = ["temp.deduct.type", "temp.deduct.call"]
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
template<class T> int f(T, Box<int, (T::value + 0)> *q) { return 42; }
int main() { return f(Host{}, nullptr); }
