/* cf-test
purpose = "An out-of-class defaulted enclosing copy must prepare the omitted arguments of its member."
clauses = ["class.copy.ctor", "dcl.fct.def.default"]
mode = "run"
result = 42
*/
struct Part {
  int n;
  Part() : n(0) {}
  Part(const Part&, int v = 42) : n(v) {}
};
struct Row {
  Part p;
  Row() = default;
  Row(const Row&);
};
Row::Row(const Row&) = default;
int main() {
  Row a;
  Row b(a);
  return b.p.n;
}
