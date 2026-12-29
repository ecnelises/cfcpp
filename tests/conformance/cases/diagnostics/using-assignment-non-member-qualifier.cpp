/* cf-test
purpose = "A template parameter is not a member type of its class."
clauses = ["temp.dep"]
mode = "diagnose"
code = "E.sema"
*/
template<class T> struct D : T {
  int x;

  void set(D v) { this->D::T::set(v.n); } // cf-fail
};
struct B {
  int n;
  void set(int i) { n = i; }
  template<class T> void put(T v) { n = v; }
};
int main() {
  D<B> d{{0}, 22};
  d.set(D<B>{{20}, 8});
  return d.n + d.x;
}
