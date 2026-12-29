/* cf-test
purpose = "Preserve a substituted qualifier when assigning the base of a class with a using-declaration."
clauses = ["temp.dep"]
mode = "run"
result = 42
*/
template<class T> struct D : T {
  using T::operator=;
  int x;
  void set(D v) { this->T::operator=(v); }
};
struct B {
  int n;
};
int main() {
  D<B> d{{0}, 22};
  d.set(D<B>{{20}, 10});
  return d.n + d.x;
}
