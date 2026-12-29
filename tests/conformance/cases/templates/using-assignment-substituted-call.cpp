/* cf-test
purpose = "Use the resolved type of a dependent base after arrow access."
clauses = ["temp.dep"]
mode = "run"
result = 42
*/
template<class T> struct D : T {
  int x;
  void set(D v) { this->T::operator=(v); }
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
