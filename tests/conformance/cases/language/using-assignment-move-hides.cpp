/* cf-test
purpose = "An implicit derived move hides a deleted base overload with matching source."
clauses = ["class.copy.assign", "namespace.udecl"]
mode = "run"
result = 42
*/
struct D;
struct B {
  int n;
  B &operator=(D &&) = delete;
};
struct D : B {
  using B::operator=;
  int extra;
};
int main() {
  D d{};
  d = D{{9}, 33};
  return d.n + d.extra;
}
