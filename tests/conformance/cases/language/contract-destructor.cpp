/* cf-test
purpose = "Check destructor postconditions after destroying members, even after an explicit return."
clauses = ["dcl.contract.func", "class.dtor", "stmt.return"]
mode = "run"
result = 42
years = [26]
*/
int step;
bool mark(int n) {
  step = step * 10 + n;
  return true;
}
struct B {
  ~B() { mark(3); }
};
struct A {
  B b;
  ~A() pre(mark(1)) post(mark(4)) {
    mark(2);
    return;
  }
};
int main() {
  {
    A a;
  }
  return step == 1234 ? 42 : 0;
}
