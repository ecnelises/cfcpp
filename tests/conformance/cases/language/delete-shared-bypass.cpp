/* cf-test
purpose = "Explicit global deletion of a shared-base array bypasses a deleted member operator."
clauses = ["expr.delete", "class.mi", "class.free"]
mode = "run"
result = 42
*/
struct NoArray {
  static void operator delete[](void *) = delete;
};
struct Base {
  virtual ~Base() {}
};
struct Joined : virtual Base, NoArray {
  int x = 21;
};
int main() {
  auto ptr = ::new Joined[2];
  int n = ptr[0].x + ptr[1].x;
  ::delete[] ptr;
  return n;
}
