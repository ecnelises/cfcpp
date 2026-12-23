/* cf-test
purpose = "Prefer an exact free conversion to an inherited implicit object conversion."
clauses = ["over.match.oper","over.match.best"]
mode = "run"
result = 42
*/
struct B {
  int operator+(int) const { return 1; }
};
struct D : B {};
int operator+(const D &, int) { return 42; }
int main() {
  D d;
  return d + 2;
}
