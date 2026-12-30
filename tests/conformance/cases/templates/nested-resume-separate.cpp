/* cf-test
purpose = "Expand two independent argument packs in one template-id."
clauses = ["temp.variadic", "temp.arg"]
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
      return v + Pack<U..., V...>::n;
    }
    static int last(int n, U...) { return n + sizeof...(U); }
  };
};
using X = A<char, short, int>;
int main() { return X::R::eval(38, 1, 2); }
