/* cf-test
purpose = "Follow a fixed local through decltype in a class template member."
clauses = ["temp.dep.type", "temp.res"]
mode = "run"
result = 42
*/
template <class T> struct Box {
  using type = T;
};
template <class T> struct Use {
  static constexpr int n = 42;
};
template <class T> struct S {
  int run() {
    Box<int> v{};
    using R = Use<decltype(v)::type>;
    return R::n;
  }
};
int main() { return S<void>{}.run(); }
