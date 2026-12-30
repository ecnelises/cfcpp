/* cf-test
purpose = "A mixed specialization must structurally match the class argument."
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
template<class T> int f(T, Box<T, T::value> q) { return 42; }
int main() { return f(Host{}, Source{}); } // cf-fail
