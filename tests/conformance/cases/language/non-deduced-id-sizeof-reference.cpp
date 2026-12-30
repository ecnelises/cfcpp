/* cf-test
purpose = "Bind a class reference after substituting a type in a constant expression."
clauses = ["temp.deduct.type", "dcl.init.ref"]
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
struct Source {
  operator Box<int, 2>() { return {}; }
};
template<class T> int f(T, Box<int, sizeof(T) + 1> const &q) { return 42; }
int main() { return f(Host{}, Source{}); }
