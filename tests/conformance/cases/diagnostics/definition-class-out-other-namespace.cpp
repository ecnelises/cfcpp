/* cf-test
purpose = "Keep declarations from a sibling namespace out of the lookup set."
clauses = ["temp.res"]
mode = "diagnose"
code = "E.lookup.name"
*/
namespace N {
struct X {
  int n = 42;
};
int get(X x) { return x.n; }
} // namespace N
namespace P {
template<class T> struct A {
  int f(T, int);
};
} // namespace P
namespace Q {
int get(int i) { return i; }
} // namespace Q
template<class T> int P::A<T>::f(T t, int n) { return get(n); } // cf-fail
int main() { return 42; }
