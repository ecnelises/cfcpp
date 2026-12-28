/* cf-test
purpose = "Expand an alias and ignore only top-level cv-qualification when matching dependent constant parameters."
clauses = ["basic.link", "temp.over.link", "temp.param"]
mode = "run"
result = 42
*/
template<class X> using Identity = X;
template<class T, const Identity<T> V> struct A;
template<typename U, U Value> struct A {
  static constexpr U n = Value;
};
template<class T, const T *P> struct B;
template<class T, T const *V> struct B { static constexpr T n = *V; };
constexpr int n = 40;
int main() { return A<int, 2>::n + B<int, &n>::n; }
