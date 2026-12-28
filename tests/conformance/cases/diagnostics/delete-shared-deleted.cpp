/* cf-test
purpose = "Ordinary array deletion still rejects an inherited deleted deallocation function after global allocation."
clauses = ["expr.delete", "class.mi", "class.free"]
mode = "diagnose"
code = "E.overload.deleted"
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
  delete[] ptr; // cf-fail
  return 42;
}
