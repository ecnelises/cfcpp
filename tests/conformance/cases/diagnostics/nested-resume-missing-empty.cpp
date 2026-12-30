/* cf-test
purpose = "Diagnose a missing dependent type when the nested class becomes necessary."
clauses = ["temp.variadic", "temp.inst"]
mode = "diagnose"
code = "E.lookup.type"
*/
template<class... U> struct Pack {
  static constexpr int n = sizeof...(U);
  using type = int;
};
template<class T, class... U> struct A {
  struct R {
    template<class... V> static int count(V...) { return sizeof...(V); }
    using I = typename Pack<U...>::missing; // cf-fail
  };
};
using X = A<char>;
int main() { return sizeof(X::R); }
