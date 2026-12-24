/* cf-test
purpose = "Sequence preconditions, body, local destruction and postconditions."
clauses = ["dcl.contract.func", "basic.contract.eval", "stmt.return"]
mode = "run"
result = 42
years = [26]
*/
int value;
bool next(int i) {
  value = value * 10 + i;
  return true;
}
struct A {
  ~A() { next(3); }
};
int f() post(next(4)) pre(next(1)) post(next(5)) {
  A a;
  next(2);
  return 42;
}
int main() { return f() == 42 && value == 12345 ? 42 : 0; }
