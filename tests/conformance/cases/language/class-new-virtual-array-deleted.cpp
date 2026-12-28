/* cf-test
purpose = "Allow scalar destruction when a class with a virtual destructor deletes its array deallocation function."
clauses = ["expr.delete", "class.free", "class.dtor"]
mode = "run"
result = 42
*/
struct Item {
  int value = 42;
  virtual ~Item() {}
  static void operator delete[](void *) = delete;
};
int main() {
  auto p = new Item;
  int n = p->value;
  delete p;
  return n;
}
