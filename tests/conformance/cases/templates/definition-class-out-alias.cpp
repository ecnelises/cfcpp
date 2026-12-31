/* cf-test
purpose = "Use an alias from the original class as a conversion."
clauses = ["temp.res"]
mode = "run"
result = 42
*/
namespace N {
struct X {
  int n = 42;
};
int get(X x) { return x.n; }
} // namespace N
template<class T> struct A {
  int f(T, int);
  using get = int;
};
template<class T> int A<T>::f(T t, int n) { return get(n); }
int main() { return A<N::X>{}.f({}, 42); }
