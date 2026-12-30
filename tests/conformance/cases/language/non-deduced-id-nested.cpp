/* cf-test
purpose = "Propagate the absence of deductions through another class template-id."
clauses = ["temp.deduct.call", "temp.deduct.type"]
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
template<class T> int f(T, Box<Box<typename T::Item>> *q) { return 42; }
int main() { return f(Host{}, nullptr); }
