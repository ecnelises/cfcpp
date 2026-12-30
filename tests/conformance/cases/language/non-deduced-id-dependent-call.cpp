/* cf-test
purpose = "Resolve a pointer conversion inside another function template."
clauses = ["temp.deduct.call", "temp.dep.candidate"]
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
template<class T> int f(T, Box<typename T::Item> *p) { return 42; }
template<class T> int apply(T t) { return f(t, nullptr); }
int main() { return apply(Host{}); }
