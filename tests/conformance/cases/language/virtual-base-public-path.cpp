/* cf-test
purpose = "A public path permits implicit conversion despite private inheritance elsewhere."
clauses = ["class.mi","class.access.base","conv.ptr"]
mode = "run"
result = 42
*/
struct V {
  int n = 42;
};
class L : private virtual V {};
struct R : public virtual V {};
struct D : L, R {};
int main() {
  D d;
  V *p = &d;
  return p->n;
}
