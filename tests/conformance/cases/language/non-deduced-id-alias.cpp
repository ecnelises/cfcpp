/* cf-test
purpose = "Deduce independently of a pointer to a dependent alias specialization."
clauses = ["temp.deduct.call", "temp.alias"]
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
template<class U> using X = Box<typename U::Item>;
template<class T> int f(T, X<T> *p) { return 42; }
int main() { return f(Host{}, nullptr); }
