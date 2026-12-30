/* cf-test
purpose = "Preserve deduction from a type next to a non-deduced constant."
clauses = ["temp.deduct.type", "temp.deduct.call"]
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
template<class T> int f(T, Box<T, T::value> *q) { return 42; }
int main() { return f(Host{}, nullptr); } // cf-fail
