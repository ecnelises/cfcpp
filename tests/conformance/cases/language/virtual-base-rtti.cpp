/* cf-test
purpose = "Dynamic casting from the virtual root finds a sibling and the complete object."
clauses = ["class.mi","expr.dynamic.cast"]
mode = "run"
result = 42
*/
struct V {
  virtual ~V() = default;
};
struct L : virtual V {};
struct R : virtual V {
  int n = 42;
};
struct D : L, R {};
int main() {
  D d;
  V *v = &d;
  R *r = dynamic_cast<R *>(v);
  return r != nullptr && dynamic_cast<void *>(v) == &d ? r->n : 1;
}
