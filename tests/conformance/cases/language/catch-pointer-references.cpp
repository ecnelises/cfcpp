/* cf-test
purpose = "An exact non-const reference aliases the exception pointer while a conversion cannot bind to that reference."
clauses = ["except.handle", "conv.ptr", "except.throw", "dcl.init.ref"]
mode = "run"
result = 42
*/
struct B {
  int v;
};
struct D : B {};
int main() {
  D a, b;
  a.v = 9;
  b.v = 42;
  try {
    try {
      throw &a;
    } catch (B *&) {
      return 1;
    } catch (D *&p) {
      p = &b;
      throw;
    }
  } catch (B *p) {
    return p == &b ? p->v : 2;
  } catch (...) {
    return 3;
  }
  return 4;
}
