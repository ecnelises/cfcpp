/* cf-test
purpose = "Resolve a user operator alongside implicit base operators through a qualifier."
clauses = ["class.copy.assign"]
mode = "run"
result = 42
*/
struct B {
  int n;
  B &operator=(int i) {
    n = i;
    return *this;
  }
};
struct D : B {
  using B::operator=;
  int x;
};
int main() {
  D d{{0}, 22};
  d.B::operator=(20);
  return d.n + d.x;
}
