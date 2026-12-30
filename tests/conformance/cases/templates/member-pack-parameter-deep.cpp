/* cf-test
purpose = "A nested class template can expand packs from two distinct enclosing scopes."
clauses = ["temp.variadic", "temp.mem.class"]
mode = "run"
result = 42
*/
template<class...> struct A {
  using type = int;
};
template<class... I> struct X {
  template<class... R> struct Y {
    template<class U, typename A<I..., U, R...>::type N = 42> int f() {
      return N;
    }
  };
};
int main() { return X<double, bool>::Y<int>{}.f<long>(); }
