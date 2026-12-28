/* cf-test
purpose = "Reconstruct virtual overload and secondary base slots for a separately compiled interface, then override them in the importer."
clauses = ["module.interface", "class.virtual", "expr.mptr.oper"]
mode = "run"
result = 42
units = ["units/semantic_virtual_slots.cppm"]
*/
import semantic_virtual_slots;

struct More : Item {
  More() : Item(10) {}
  int value(int x) const override { return n + 12 * x; }
};
int read(const Item &i) {
  auto p = &Item::value;
  if (i.tag() != 10 || i.scale(char(3)) != 7 || i.add(5) != 20) return 1;
  if ((i.*p)(2) != 34 || i.value(3) != 46 || i.Item::value(2) != 12) return 2;
  return check(i, i);
}
int main() {
  More m;
  return read(m);
}
