/* cf-test
purpose = "Resume after a nested alias template."
clauses = ["temp.variadic", "temp.alias"]
mode = "run"
result = 42
*/
template<class... U> struct Pack {
  static constexpr int n = sizeof...(U);
  using type = int;
};
template<class T, class... U> struct A {
  struct R {
    template<class T2> using P = T2;
    using I = typename Pack<U...>::type;
    static int eval(I i) { return i; }
  };
};
using X = A<char, long>;
int main() { return X::R::eval(42); }
