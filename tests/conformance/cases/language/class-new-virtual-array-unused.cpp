/* cf-test
purpose = "Do not demand an unused class array deallocation definition when destroying a single object."
clauses = ["expr.delete", "class.free", "basic.def.odr"]
mode = "run"
result = 42
*/
struct Item {
  int value = 42;
  virtual ~Item() {}
  static void operator delete[](void *);
};
int main() {
  auto p = new Item;
  int n = p->value;
  delete p;
  return n;
}
