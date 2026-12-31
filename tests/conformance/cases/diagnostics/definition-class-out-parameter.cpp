/* cf-test
purpose = "Check a fixed parameter at the member definition."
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
template<class T> int A<T>::f(T t, int n) { return missing(n); } // cf-fail
int main() { return 42; }
