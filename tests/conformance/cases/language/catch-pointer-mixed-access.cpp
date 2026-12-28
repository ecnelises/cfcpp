/* cf-test
purpose = "A public virtual path permits adjustment to a unique shared base despite another private path."
clauses = ["except.handle", "class.access.base", "conv.ptr"]
mode = "run"
result = 42
*/
struct B {
  int x = 42;
};
struct L : private virtual B {};
struct R : public virtual B {};
struct D : L, R {};
int main() {
  D d;
  try {
    throw &d;
  } catch (const B *p) {
    return p == static_cast<B *>(&d) ? p->x : 1;
  } catch (...) {
    return 2;
  }
  return 3;
}
