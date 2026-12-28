/* cf-test
purpose = "Adjust a thrown pointer for a secondary public base and leave the original exception intact on rethrow."
clauses = ["except.handle", "conv.ptr", "except.throw"]
mode = "run"
result = 42
*/
struct L {
  int k = 2;
};
struct R {
  int n = 40;
};
struct D : L, R {};
int main() {
  D d;
  try {
    try {
      throw &d;
    } catch (R *const &q) {
      if (q != static_cast<R *>(&d))
        return 1;
      q->n += 2;
      throw;
    }
  } catch (D *p) {
    return p == &d ? p->n : 2;
  } catch (...) {
    return 3;
  }
  return 4;
}
