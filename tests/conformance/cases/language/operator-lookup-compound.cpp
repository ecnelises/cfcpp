/* cf-test
purpose = "Call an inherited compound assignment operator and retain the reference result."
clauses = ["over.match.oper","over.binary"]
mode = "run"
result = 42
*/
struct B {
  int n;
  B &operator+=(int x) {
    n += x;
    return *this;
  }
};
struct D : B {};
int main() {
  D d{{35}};
  return (d += 7).n;
}
