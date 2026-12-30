/* cf-test
purpose = "Check the arity of a later expanded parameter list."
clauses = ["temp.variadic", "over.match"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class... U> struct Pack {
  static constexpr int n = sizeof...(U);
  using type = int;
};
template<class T, class... U> struct A {
  struct R {
    template<class... V> static int count(V...) { return sizeof...(V); }
    static int eval(int n, U...) { return n + sizeof...(U); }
  };
};
using X = A<char, short, int>;
int main() { return X::R::eval(40, 1, 2, 1); } // cf-fail
