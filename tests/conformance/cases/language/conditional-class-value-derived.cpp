/* cf-test
purpose = "Form the base class result without converting to an integer."
clauses = ["expr.cond", "class.derived"]
mode = "run"
result = 42
*/
struct S {
  int i;
  operator int() const { return 0; }
};
struct D : S {};
int f(bool b) {
  const S c{42};
  D d{{42}};
  return (b ? D{{42}} : c).i;
}
int main() { return f(1) + f(0) - 42; }
