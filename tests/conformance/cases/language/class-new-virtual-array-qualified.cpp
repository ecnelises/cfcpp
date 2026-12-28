/* cf-test
purpose = "Global array new and delete bypass a deleted array deallocation member even with a virtual destructor."
clauses = ["expr.delete", "expr.new", "class.free"]
mode = "run"
result = 42
*/
struct Item {
  virtual ~Item() {}
  static void operator delete[](void *) = delete;
  int value = 21;
};
int main() {
  auto p = ::new Item[2];
  int n = p[0].value + p[1].value;
  ::delete[] p;
  return n;
}
