/* cf-test
purpose = "Keep structural deduction for the underlying class of a reference parameter."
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
struct Source {
  operator Box<int, 2>() { return {}; }
};
template<class T> int f(T, Box<T, T::value> const &q) { return 42; }
int main() { return f(Host{}, Source{}); } // cf-fail
