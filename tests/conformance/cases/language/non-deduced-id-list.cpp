/* cf-test
purpose = "List-initialize the substituted class parameter."
clauses = ["temp.deduct.call", "dcl.init.list"]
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
template<class T> int f(T, Box<typename T::Item> p) { return p.n; }
int main() { return f(Host{}, {42}); }
