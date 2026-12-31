/* cf-test
purpose = "Find the static member in the original class declaration."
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
  static int get(int i) { return i; }
};
template<class T> int A<T>::f(T t, int n) { return get(n); }
int main() { return A<N::X>{}.f({}, 42); }
