/* cf-test
purpose = "An array member unwinds earlier elements when a default argument throws before invoking a potentially throwing constructor."
clauses = ["class.copy.ctor", "except.ctor", "except.spec", "dcl.fct.default"]
mode = "run"
result = 42
*/
int calls;
int dropped;
int next() {
  if (++calls == 2)
    throw 41;
  return calls;
}
struct Item {
  int copied;
  Item() : copied(0) {}
  Item(const Item&, int n = next()) : copied(n) {}
  ~Item() { dropped += copied; }
};
struct Block { Item a[3]; };
int main() {
  Block a{};
  try {
    Block b = a;
  } catch (int n) {
    return n + dropped;
  }
  return 0;
}
