/* cf-test
purpose = "Exclude functions declared after the member definition."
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
};
template<class T> int A<T>::f(T t, int n) { return get(n); } // cf-fail
int get(int i) { return i; }
int main() { return 42; }
