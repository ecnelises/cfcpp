/* cf-test
purpose = "Keep the direct aggregate argument viable alongside a deleted copy constructor."
clauses = ["over.match.list", "over.match.ctor", "dcl.init.aggr"]
mode = "run"
result = 42
*/
struct Pair {
  int a, b;
};
struct Entry {
  Pair p;
};
struct Box {
  int n;
  explicit Box(Entry value) : n(value.p.a * value.p.b) {}
  Box(const Box &) = delete;
};
int main() {
  Box b({{6, 7}});
  return b.n;
}
