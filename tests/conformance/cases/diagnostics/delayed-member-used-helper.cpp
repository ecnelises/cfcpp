/* cf-test
purpose = "Check the dependent assertion in an odr-used member."
clauses = ["temp.inst"]
mode = "diagnose"
code = "E.static_assert"
*/
struct T;
template<class U> struct M {
  void f() { static_assert(sizeof(U) > 8); } // cf-fail
};
void g(M<T> &m) { m.f(); }
struct T {
  int n = 42;
};
int main() { return 42; }
