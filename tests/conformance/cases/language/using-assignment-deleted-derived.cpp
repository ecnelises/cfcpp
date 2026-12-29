/* cf-test
purpose = "A deleted derived copy leaves a distinct inherited overload callable."
clauses = ["class.copy.assign"]
mode = "run"
result = 42
*/
struct Base {
  int n;
};
struct D : Base {
  using Base::operator=;
  int extra;
  D &operator=(const D &) = delete;
};
int main() {
  Base src{20};
  D obj{{0}, 22};
  obj = src;
  return obj.n + obj.extra;
}
