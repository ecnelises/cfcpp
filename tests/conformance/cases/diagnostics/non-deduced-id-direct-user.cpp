/* cf-test
purpose = "Deduction does not apply a class conversion to match a deducible template-id."
clauses = ["temp.deduct.call", "temp.deduct.type"]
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
template<class T> int f(T, Box<T> q) { return 42; }
int main() { return f(Host{}, Source{}); } // cf-fail
