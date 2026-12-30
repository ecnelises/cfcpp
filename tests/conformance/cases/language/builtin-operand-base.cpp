/* cf-test
purpose = "Access the field of a secondary base through the selected conversion."
clauses = ["over.built", "class.conv.fct"]
mode = "run"
result = 42
*/
struct B {
  int n = 42;
  operator int() const { return n; }
};
struct A {
  int a = 0;
};
struct C : A, B {};
int main() { return +C{}; }
