/* cf-test
purpose = "A derived integer overload coexists with inherited base assignment."
clauses = ["over.match.oper"]
mode = "run"
result = 42
*/
struct Base {
  int n;
};
struct C : Base {
  using Base::operator=;
  C &operator=(int x) {
    n = x;
    return *this;
  }
};
int main() {
  C c;
  c = 2;
  int x = c.n;
  c = Base{40};
  return x + c.n;
}
