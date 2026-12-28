/* cf-test
purpose = "Use inherited scalar new and sized delete through an imported secondary base, retaining the dynamic size and destructor order."
clauses = ["module.interface", "expr.new", "expr.delete", "class.virtual"]
units = ["units/semantic_storage.cppm"]
mode = "run"
result = 42
*/
import semantic_storage;
struct Extended : Item { int more[5]; };
int main() {
  Extended *p = new Extended;
  Right *q = p;
  int result = p->first() + q->second();
  delete q;
  if (events() != 1234)
    return 1;
  q = new Item;
  ::delete q;
  return events() == 123 ? result : 2;
}
