/* cf-test
purpose = "Preserve the derived object during template argument deduction across multiple inheritance"
clauses = ["dcl.fct","class.derived","temp.deduct.call"]
mode = "run"
result = 42
years = [23,26]
*/
struct B {
  int get(this auto &&s) { return s.x; }
};
struct A {
  int y;
};
struct S : A, B {
  int x;
};
int main() {
  S s{{7}, {}, 42};
  return s.get();
}
