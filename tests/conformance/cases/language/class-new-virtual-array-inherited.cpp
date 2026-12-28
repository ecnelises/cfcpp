/* cf-test
purpose = "Look up inherited array deallocation only when required by a new or delete expression."
clauses = ["expr.delete", "class.member.lookup", "class.dtor"]
mode = "run"
result = 42
*/
struct A {
  static void operator delete[](void *);
};
struct B {
  static void operator delete[](void *);
};
struct Item : A, B {
  int value = 42;
  virtual ~Item() {}
};
int main() {
  auto p = new Item;
  int n = p->value;
  delete p;
  return n;
}
