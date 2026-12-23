/* cf-test
purpose = "Assign the base subobject of a derived source through an implicit candidate"
clauses = ["class.copy.assign","over.match.oper","over.match.best"]
mode = "run"
result = 42
*/
struct B {
  int n;
  B &operator=(int v) {
    n = v;
    return *this;
  }
};
struct D : B {};
int main() {
  B a{};
  D b{{42}};
  a = b;
  return a.n;
}
