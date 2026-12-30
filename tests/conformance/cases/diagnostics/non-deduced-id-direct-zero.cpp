/* cf-test
purpose = "A zero literal cannot match a pointer with a deducible type argument."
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
template<class T> int f(T, Box<T> *q) { return 42; }
int main() { return f(Host{}, 0); } // cf-fail
