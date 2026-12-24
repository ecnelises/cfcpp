/* cf-test
purpose = "Use the explicitly selected path to a repeated non-virtual base subobject."
clauses = ["expr.ref", "basic.lookup.qual", "class.member.lookup", "class.mi"]
mode = "run"
result = 42
*/
struct Base {
  int n;
  int get() { return n; }
};
struct Left : Base {};
struct Right : Base {};
struct Both : Left, Right {};
int main() {
  Both d;
  d.Left::n = 19;
  d.Right::n = 23;
  return d.Left::get() + d.Right::get();
}
