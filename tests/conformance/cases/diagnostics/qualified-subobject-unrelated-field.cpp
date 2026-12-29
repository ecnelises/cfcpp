/* cf-test
purpose = "Reject referring to a qualified field without a suitable object."
clauses = ["temp.dep.type"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct D {
  int x;

  void set(D v) { T::n = v.n; } // cf-fail
};
struct B {
  int n;
  void set(int i) { n = i; }
  template<class T> void put(T v) { n = v; }
};
int main() {
  D<B> d{0};
  d.set(d);
  return 42;
}
