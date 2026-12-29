/* cf-test
purpose = "Deduce a member pointer when a destructor suppresses the move candidate."
clauses = ["class.copy.assign", "over.over"]
mode = "run"
result = 42
*/
struct B {
  int n;
  ~B() {}
};
struct D : B {
  using B::operator=;
  int x;
};
int main() {
  D d{{0}, 22};
  auto a = &B::operator=;
  (d.*a)(B{20});
  return d.n + d.x;
}
