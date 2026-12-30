/* cf-test
purpose = "Deduce a parameter after substituting an empty class pack."
clauses = ["temp.variadic", "temp.deduct.call"]
mode = "run"
result = 42
*/
template<class... U> struct Pack {
  static constexpr int n = sizeof...(U);
  using type = int;
};
template<class T, class... U> struct A {
  struct R {
    template<class Z> static int eval(Pack<U...>, Z v) { return v; }
  };
};
using X = A<char>;
int main() { return X::R::eval(Pack<>{}, 42); }
