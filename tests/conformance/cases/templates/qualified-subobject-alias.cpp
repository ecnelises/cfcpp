/* cf-test
purpose = "Qualify a base through a block alias to a template argument."
clauses = ["temp.dep.type"]
mode = "run"
result = 42
*/
namespace inner {
struct B {
  int n;
};
} // namespace inner

template<class T> struct D : T {
  int x;
  void set(D v) {
    using Path = T;
    this->Path::n = v.n;
  }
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
