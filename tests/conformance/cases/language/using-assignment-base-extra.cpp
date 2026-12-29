/* cf-test
purpose = "A base integer overload and the implicit base assignment remain visible together."
clauses = ["over.match.oper"]
mode = "run"
result = 42
*/
struct Base {
  int n;
  Base &operator=(int x) {
    n = x;
    return *this;
  }
};
struct C : Base {
  using Base::operator=;
};
int main() {
  C c;
  c = 20;
  int x = c.n;
  c = Base{22};
  return x + c.n;
}
