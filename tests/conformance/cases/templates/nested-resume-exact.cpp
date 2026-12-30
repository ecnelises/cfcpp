/* cf-test
purpose = "Prefer the ordinary member when conversions tie."
clauses = ["temp.variadic", "over.match.best"]
mode = "run"
result = 42
*/
template<class... U> struct Pack {
  static constexpr int n = sizeof...(U);
  using type = int;
};
template<class T, class... U> struct A {
  struct R {
    template<class... V> static int eval(V...) { return 1; }
    static int eval(int n, U...) { return n + sizeof...(U); }
  };
};
using X = A<char, long>;
int main() { return X::R::eval(41, 1L); }
