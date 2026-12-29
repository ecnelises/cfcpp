/* cf-test
purpose = "Prefer base move to a deleted const-reference overload for a temporary."
clauses = ["over.match.oper"]
mode = "run"
result = 42
*/
struct Base {
  int n;
};
struct D : Base {
  using Base::operator=;
  int extra;
  D &operator=(const Base &) = delete;
};
int main() {
  D obj{{0}, 22};
  obj = Base{20};
  return obj.n + obj.extra;
}
