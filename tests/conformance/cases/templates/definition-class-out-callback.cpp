/* cf-test
purpose = "Call a function pointer field in the external definition."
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
  int (*get)(int) = +[](int i) { return i; };
};
template<class T> int A<T>::f(T t, int n) { return get(n); }
int main() { return A<N::X>{}.f({}, 42); }
