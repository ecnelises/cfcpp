/* cf-test
purpose = "Bind the class from a later argument before checking a null pointer."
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
template<class T> int f(Box<typename T::Item, T::value> *p, T) { return 42; }
int main() { return f(nullptr, Host{}); }
