/* cf-test
purpose = "Delete a secondary base whose defining translation unit uses no allocation expressions."
clauses = ["class.free", "expr.delete", "class.virtual"]
units = ["units/class-new-virtual-units.cc"]
mode = "run"
result = 42
*/
extern int trace;
struct First {
  virtual int value() const { return 40; }
};
struct Base {
  virtual ~Base();
};
struct Item : First, Base {
  Item();
  ~Item() override;
};
int main() {
  Item *p = new Item;
  int n = p->value();
  Base *b = p;
  delete b;
  return trace == 12 ? n + 2 : 1;
}
