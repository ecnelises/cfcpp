/* cf-test
purpose = "Use a template default to form a pointer type after deduction."
clauses = ["temp.deduct.call", "temp.param"]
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
template<class T = Host> int f(Box<typename T::Item> *p) { return 42; }
int main() { return f(nullptr); }
