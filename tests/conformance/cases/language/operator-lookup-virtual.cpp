/* cf-test
purpose = "Dispatch a selected operator virtually through the base object."
clauses = ["over.match.oper","class.virtual"]
mode = "run"
result = 42
*/
struct B {
  virtual int operator()(int n) const { return 1; }
  virtual int operator+(int n) const { return 1; }
};
struct D : B {
  int operator+(int n) const override { return n; }
};
int add(B &b) { return b + 42; }
int main() {
  D d;
  return add(d);
}
