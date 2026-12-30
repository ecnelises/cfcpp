/* cf-test
purpose = "Substitute the enclosing pack in a later function body."
clauses = ["temp.variadic", "temp.inst"]
mode = "run"
result = 42
*/
template<class... U> struct Pack {
  static constexpr int n = sizeof...(U);
  using type = int;
};
template<class T, class... U> struct A {
  struct R {
    template<class... V> static int count(V...) { return sizeof...(V); }
    static int f() { return Pack<U...>::n; }
  };
};
using X = A<char, short, int>;
int main() { return 40 + X::R::f(); }
