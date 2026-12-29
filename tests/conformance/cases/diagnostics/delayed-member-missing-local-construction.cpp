/* cf-test
purpose = "Check the member used by local object construction."
clauses = ["temp.point"]
mode = "diagnose"
code = "E.sema"
*/
struct T;
template<class X> struct M {
  int n;
  M() : n(X{}.n) {} // cf-fail
};
struct O {
  int get() {
    M<T> m;
    return m.n;
  }
};
int main() { return 42; }
