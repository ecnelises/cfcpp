/* cf-test
purpose = "A matching user overload in the derived class supersedes the base declaration."
clauses = ["over.match.oper", "namespace.udecl"]
mode = "run"
result = 42
*/
struct Base {
  int n;
};
struct D : Base {
  using Base::operator=;
  int extra;
  D &operator=(const Base &b) {
    n = b.n;
    return *this;
  }
};
int main() {
  Base src{20};
  D obj{{0}, 22};
  obj = src;
  return obj.n + obj.extra;
}
