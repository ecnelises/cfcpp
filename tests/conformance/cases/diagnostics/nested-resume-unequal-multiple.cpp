/* cf-test
purpose = "Reject mismatched lengths when neither pack is empty."
clauses = ["temp.variadic"]
mode = "diagnose"
code = "E.template.pack"
*/
template<class... U> struct Pack {
  static constexpr int n = sizeof...(U);
  using type = int;
};
template<class T, class... U> struct A {
  struct R {
    template<class... V> static int eval(int v, V...) {
      return v + Pack<decltype(U() + V())...>::n; // cf-fail
    }
    static int last(int n, U...) { return n + sizeof...(U); }
  };
};
using X = A<char, short, int>;
int main() { return X::R::eval(40, 1, 2, 1, 1); }
