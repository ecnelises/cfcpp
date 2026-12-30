/* cf-test
purpose = "Pair one enclosing and one deduced argument."
clauses = ["temp.variadic", "temp.deduct"]
mode = "run"
result = 42
*/
template<class... U> struct Pack {
  static constexpr int n = sizeof...(U);
  using type = int;
};
template<class T, class... U> struct A {
  struct R {
    template<class... V> static int eval(int v, V...) {
      return v + Pack<decltype(U() + V())...>::n;
    }
    static int last(int n, U...) { return n + sizeof...(U); }
  };
};
using X = A<char, long>;
int main() { return X::R::eval(41, 1L); }
