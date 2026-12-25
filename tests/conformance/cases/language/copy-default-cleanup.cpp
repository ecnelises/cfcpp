/* cf-test
purpose = "A throwing default argument destroys only the already completed copies of preceding elements."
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
  Item(const Item&, int n = next()) noexcept : copied(n) {}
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
