/* cf-test
purpose = "Resume outer parameter expansion and instantiate the inner function template."
clauses = ["temp.variadic", "temp.mem"]
mode = "run"
result = 42
*/
template<class T, class... U> struct A {
  using I = int;
  static constexpr int k = 42;
};
template<class K, class T, class... U> struct B {
  struct R {
    template<class Z> int f(Z i) { return A<T, U...>::k + i - 42; }
  };
  R run(T &, A<T, U...> &, U...) { return R{}; }
};
extern template struct B<A<char>, int, long, char>;
template struct B<A<char>, int, long, char>;
using X = B<A<char>, int, long, char>;
int main() {
  int j = 0;
  A<int, long, char> a;
  return X{}.run(j, a, 1L, 'a').f(42);
}
