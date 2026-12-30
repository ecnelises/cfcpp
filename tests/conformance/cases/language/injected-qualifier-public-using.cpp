/* cf-test
purpose = "A public using-declaration can expose a nested type."
clauses = ["class.access.base"]
mode = "run"
result = 42
*/
struct B {
  struct V {
    int n = 42;
  };
};
class D : B {
public:
  using B::V;
};
int main() {
  D::V v;
  return v.n;
}
