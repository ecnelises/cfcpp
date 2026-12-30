/* cf-test
purpose = "Check a call requirement after substituting the enclosing type."
clauses = ["temp.deduct.call", "expr.prim.req"]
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
template<class T> int f(T, Box<typename T::Item> *);
template<class T>
concept Good = requires(T t) { f(t, nullptr); };
static_assert(Good<Host> && !Good<int>);
int main() { return 42; }
