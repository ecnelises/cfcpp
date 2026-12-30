/* cf-test
purpose = "Ignore a parameter used only in a decltype operand when matching the pointer."
clauses = ["temp.deduct.call", "dcl.type.decltype"]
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
template<class T> int f(T, Box<decltype(T{}.value)> *q) { return 42; }
int main() { return f(Host{}, nullptr); }
