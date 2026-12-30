/* cf-test
purpose = "Construct the substituted target from a conversion function."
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
struct Source {
  operator Box<int, 2>() { return {}; }
};
template<class T> int f(T, Box<int, T::value> q) { return 42; }
int main() { return f(Host{}, Source{}); }
