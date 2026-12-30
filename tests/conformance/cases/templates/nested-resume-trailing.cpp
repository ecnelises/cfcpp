/* cf-test
purpose = "Use expanded arguments in a trailing return type."
clauses = ["temp.variadic", "dcl.fct"]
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
    static auto eval(int v) -> typename Pack<U...>::type { return v; }
  };
};
using X = A<char, short, int>;
int main() { return X::R::eval(42); }
