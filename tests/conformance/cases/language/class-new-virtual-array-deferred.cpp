/* cf-test
purpose = "Skip an unused dependent member deallocator when both array expressions select global storage."
clauses = ["expr.delete", "temp.inst", "class.free"]
mode = "run"
result = 42
*/
struct Token {};
template<class T> struct Item {
  int value = 21;
  virtual ~Item() {}
  static void operator delete[](void *) { T::missing(); }
};
int main() {
  auto *p = ::new Item<Token>[2];
  int n = p[0].value + p[1].value;
  ::delete[] p;
  return n;
}
