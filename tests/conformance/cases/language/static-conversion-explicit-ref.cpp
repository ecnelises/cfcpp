/* cf-test
purpose = "Direct reference initialization through a named cast considers explicit conversion functions."
clauses = ["expr.static.cast", "dcl.init.ref", "over.match.ref"]
mode = "run"
result = 42
*/
struct Ref {
  int n;
  explicit operator int&() { return n; }
};
int main() {
  Ref item{0};
  static_cast<int&>(item) = 42;
  return item.n;
}
