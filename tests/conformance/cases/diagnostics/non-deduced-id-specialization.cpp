/* cf-test
purpose = "A pointer to the wrong class specialization cannot satisfy the conversion."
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
  Box<long> b;
  return f(Host{}, &b); // cf-fail
}
