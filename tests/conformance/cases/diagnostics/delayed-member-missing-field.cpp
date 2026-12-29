/* cf-test
purpose = "Check that the completed type actually supplies the requested member."
clauses = ["temp.point"]
mode = "diagnose"
code = "E.lookup.member"
*/
struct T;
template<class X> struct M {
  int f() { return X{}.n; } // cf-fail
};
int read(M<T> &m) { return m.f(); }
struct T {};
int main() {
  M<T> m;
  return read(m);
}
