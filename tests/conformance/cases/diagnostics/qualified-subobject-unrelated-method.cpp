/* cf-test
purpose = "Reject referring to an unrelated non-static member function."
clauses = ["temp.dep.type"]
mode = "diagnose"
code = "E.class.conversion"
*/
template<class T> struct D {
  int x;

  void set(D v) { T::set(42); } // cf-fail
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
