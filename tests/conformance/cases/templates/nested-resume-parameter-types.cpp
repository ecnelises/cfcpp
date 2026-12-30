/* cf-test
purpose = "Substitute several arguments in a dependent parameter type after a nested member template."
clauses = ["temp.variadic", "temp.dep"]
mode = "run"
result = 42
*/
template<class T, class... U> struct A {
  using I = int;
  static constexpr int k = 42;
};
template<class K, class T, class... U> struct B {
  struct R {
    template<class Z> int g(Z v) { return v; }
    int f(typename A<T, U...>::I i) { return i; }
  };
  R run(T &, A<T, U...> &, U...) { return R{}; }
};
using X = B<A<char>, int, long, char>;
int main() {
  int j = 0;
  A<int, long, char> a;
  return X{}.run(j, a, 1L, 'a').f(42);
}
