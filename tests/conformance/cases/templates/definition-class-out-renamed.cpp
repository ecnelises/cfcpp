/* cf-test
purpose = "Preserve a renamed outer template parameter."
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
};
template<class Y> int A<Y>::f(Y t, int n) { return get(t); }
int main() { return A<N::X>{}.f({}, 42); }
