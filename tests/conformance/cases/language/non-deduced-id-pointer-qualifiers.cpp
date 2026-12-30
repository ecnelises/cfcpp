/* cf-test
purpose = "Preserve nested pointer qualifiers in the substituted parameter type."
clauses = ["temp.deduct.call", "conv.qual"]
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
template<class T> int f(T, Box<typename T::Item> const *volatile *p) {
  return 42;
}
int main() { return f(Host{}, nullptr); }
