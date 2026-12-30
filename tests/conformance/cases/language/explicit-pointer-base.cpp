/* cf-test
purpose = "Keep a valid inverse derived-to-base conversion available."
clauses = ["expr.cast", "expr.static.cast"]
mode = "run"
result = 42
*/
struct Base {
  int a;
};
struct Child : Base {
  int b;
};
int main() {
  Child c{{42}, 1};
  Base *p = &c;
  return ((Child *)p)->a;
}
