/* cf-test
purpose = "Reject a pointer conversion that would bypass a deducible type."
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
struct Ptr {
  operator Box<int, 2> *() { return nullptr; }
};
template<class T> int f(T, Box<T, T::value> const *q) { return 42; }
int main() { return f(Host{}, Ptr{}); } // cf-fail
