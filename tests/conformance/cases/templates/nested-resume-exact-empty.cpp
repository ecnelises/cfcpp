/* cf-test
purpose = "Rank a non-template member after removing its empty trailing pack."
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
using X = A<char>;
int main() { return X::R::eval(42); }
