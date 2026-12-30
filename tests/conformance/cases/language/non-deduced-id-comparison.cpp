/* cf-test
purpose = "Use a nested type and constant from the first argument with a null pointer in the last position."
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
using B = Box<int>;
template<class T>
int f(T &, Box<typename T::Item, T::value> &b,
      Box<typename T::Item, T::value> *p) {
  return b.n;
}
int main() {
  Host t;
  B v;
  return f(t, v, nullptr);
}
