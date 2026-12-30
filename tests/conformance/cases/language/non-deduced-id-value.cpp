/* cf-test
purpose = "A qualified value can be the only dependent argument in the specialization."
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
template<class T> int f(T, Box<int, T::value> *q) { return 42; }
int main() { return f(Host{}, nullptr); }
