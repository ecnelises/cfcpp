/* cf-test
purpose = "A class in a different namespace cannot complete the requested type."
clauses = ["temp.point"]
mode = "diagnose"
code = "E.sema"
*/
struct T;
template<class X> struct M {
  int f() { return X{}.n; } // cf-fail
};
int read(M<T> &m) { return m.f(); }
namespace N {
struct T {
  int n = 42;
};
} // namespace N
int main() { return 42; }
