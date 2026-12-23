/* cf-test
purpose = "An intermediate copy initializer does not cause a second virtual base copy."
clauses = ["class.mi","class.copy.ctor"]
mode = "run"
result = 42
*/
struct V {
  int n;
  V(int x) : n(x) {}
  V(const V &r) : n(r.n + 1) {}
};
struct B : virtual V {
  B() : V(2) {}
  B(const B &x) : V(x) {}
};
struct D : B {
  D() : V(41) {}
};
int main() {
  D a;
  D b(a);
  return b.n;
}
