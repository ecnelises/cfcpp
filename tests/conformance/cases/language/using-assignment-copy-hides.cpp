/* cf-test
purpose = "An implicit derived copy hides a deleted base overload with matching source."
clauses = ["class.copy.assign", "namespace.udecl"]
mode = "run"
result = 42
*/
struct D;
struct B {
  int n;
  B &operator=(const D &) = delete;
};
struct D : B {
  using B::operator=;
  int extra;
};
int main() {
  D d{};
  const D v{{11}, 31};
  d = v;
  return d.n + d.extra;
}
