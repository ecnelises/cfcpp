/* cf-test
purpose = "A substituted parameter still requires an implicit conversion from the pointer."
clauses = ["temp.deduct.call", "conv.ptr"]
mode = "diagnose"
code = "E.overload.none"
*/
struct Host {
  using Item = int;
  static constexpr int value = 2;
};
template<class T, int N = 2> struct Box {
  int n = 42;
};
template<class T> int f(T, Box<typename T::Item> *p) { return 42; }
int main() {
  int n;
  return f(Host{}, &n); // cf-fail
}
