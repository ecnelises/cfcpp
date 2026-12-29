/* cf-test
purpose = "Address the derived non-throwing move assignment."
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
  using Op = D &(D::*)(D &&) noexcept;
  Op op = &D::operator=;
  (obj.*op)(D{{11}, 31});
  return obj.n + obj.extra;
}
