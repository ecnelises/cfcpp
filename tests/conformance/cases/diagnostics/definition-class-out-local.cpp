/* cf-test
purpose = "Check the type of a local initialized from a parameter."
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
template<class T> struct A {
  int f(T, int);
  int z = 42;
};
template<class T> int A<T>::f(T t, int n) {
  int m = n;
  return missing(m); // cf-fail
}
int main() { return 42; }
