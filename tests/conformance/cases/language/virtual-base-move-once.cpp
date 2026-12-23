/* cf-test
purpose = "An implicit move constructor consumes a shared virtual base exactly once."
clauses = ["class.mi","class.copy.ctor"]
mode = "run"
result = 42
*/
struct V {
  int n = 42;
  V() = default;
  V(const V &) = delete;
  V(V &&r) : n(r.n) { r.n = 0; }
};
struct A : virtual V {};
struct B : virtual V {};
struct D : A, B {};
int main() {
  D a;
  D b(static_cast<D &&>(a));
  return a.n + b.n;
}
