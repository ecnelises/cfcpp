/* cf-test
purpose = "Bind the converted temporary to a reference to a substituted specialization."
clauses = ["temp.deduct.call", "dcl.init.ref"]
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
template<class T> int f(T, Box<typename T::Item, T::value> const &q) {
  return 42;
}
int main() { return f(Host{}, Source{}); }
