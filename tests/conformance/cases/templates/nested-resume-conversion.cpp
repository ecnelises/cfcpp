/* cf-test
purpose = "Prefer the template when an exact match avoids narrowing to short."
clauses = ["temp.variadic", "over.match.best"]
mode = "run"
result = 1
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
using X = A<char, short, int>;
int main() { return X::R::eval(40, 1, 2); }
