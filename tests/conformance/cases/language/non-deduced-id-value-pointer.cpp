/* cf-test
purpose = "Perform a user-defined pointer conversion after substituting a dependent constant."
clauses = ["temp.deduct.type", "class.conv.fct"]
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
struct Ptr {
  operator Box<int, 2> *() { return nullptr; }
};
template<class T> int f(T, Box<int, T::value> const *q) { return 42; }
int main() { return f(Host{}, Ptr{}); }
