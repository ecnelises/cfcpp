/* cf-test
purpose = "Do not grant access from the caller when instantiating the specialization."
clauses = ["temp.point"]
mode = "diagnose"
code = "E.member.access"
*/
struct T;
template<class X> struct M {
  int f() { return X{}.n; } // cf-fail
};
int read(M<T> &m) { return m.f(); }
class T {
  int n = 42;
};
int main() {
  M<T> m;
  return read(m);
}
