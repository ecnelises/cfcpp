/* cf-test
purpose = "Bind a template parameter with the same spelling as the substituted class."
clauses = ["temp.dep.type"]
mode = "run"
result = 42
*/
namespace inner {
struct B {
  int n;
};
} // namespace inner
using inner::B;
template<class B> struct D : B {
  int x;
  void set(D v) { this->B::n = v.n; }
};
namespace alt {
struct B {
  int n;
};
} // namespace alt
int main() {
  D<alt::B> d{{0}, 22};
  d.set(D<alt::B>{{20}, 8});
  return d.n + d.x;
}
