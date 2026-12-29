/* cf-test
purpose = "Select a derived copy by its own pointer type."
clauses = ["over.over"]
mode = "run"
result = 42
*/
struct Base {
  int n;
};
struct D : Base {
  using Base::operator=;
  int extra;
};
int main() {
  D obj{{0}, 22};
  using Op = D &(D::*)(const D &);
  Op op = &D::operator=;
  (obj.*op)(D{{14}, 28});
  return obj.n + obj.extra;
}
