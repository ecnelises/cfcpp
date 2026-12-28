/* cf-test
purpose = "Pointer handlers skip private, protected and ambiguous class conversions even at a privileged throw site."
clauses = ["except.handle", "class.access.base", "conv.ptr"]
mode = "run"
result = 42
*/
struct B {
  int n = 42;
};
struct Private : private B {
  void raise() { throw this; }
};
struct Protected : protected B {
  void raise() { throw this; }
};
struct L : B {};
struct R : B {};
struct D : L, R {};
int main() {
  Private p;
  Protected q;
  D both;
  int n = 0;
  try {
    p.raise();
  } catch (B *) {
    return 1;
  } catch (Private *) {
    n += 10;
  }
  try {
    q.raise();
  } catch (B *) {
    return 2;
  } catch (void *v) {
    if (v == &q)
      n += 12;
  }
  try {
    throw &both;
  } catch (B *) {
    return 3;
  } catch (R *r) {
    if (r == static_cast<R *>(&both))
      n += 20;
  }
  return n;
}
