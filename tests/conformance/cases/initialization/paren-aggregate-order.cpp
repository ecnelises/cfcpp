/* cf-test
purpose = "A parenthesized aggregate accepts narrowing, initializes elements in order and uses default member initializers."
clauses = ["dcl.init", "dcl.init.aggr", "dcl.init.list", "intro.execution"]
mode = "run"
result = 42
*/
int next;
struct Leaf { int a, b; };
struct Row {
  Leaf first;
  int x;
  int y = ++next;
};
constexpr int value() {
  struct Pair { int a; int b = a + 2; };
  Pair p(20.5);
  return p.a + p.b;
}
static_assert(value() == 42);
int main() {
  Row row({++next, ++next}, ++next);
  if (row.first.a != 1 || row.first.b != 2 || row.x != 3 || row.y != 4)
    return 1;
  Row second = Row(Leaf{19, 20}, 3, 0);
  return second.first.a + second.first.b + second.x;
}
