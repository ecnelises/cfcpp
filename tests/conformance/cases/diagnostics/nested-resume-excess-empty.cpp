/* cf-test
purpose = "Reject an extra argument after removing an empty pack."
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
using X = A<char>;
int main() { return X::R::eval(42, 1); } // cf-fail
