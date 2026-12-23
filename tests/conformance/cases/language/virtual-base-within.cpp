/* cf-test
purpose = "A non-virtual subobject inside a shared virtual base is also unique."
clauses = ["class.mi","conv.ptr"]
mode = "run"
result = 42
*/
struct X {
  int n = 1;
};
struct V : X {};
struct L : virtual V {};
struct R : virtual V {};
struct D : L, R {};
int main() {
  D d;
  L &l = d;
  R &r = d;
  X *p = &l;
  r.n = 42;
  return p->n;
}
