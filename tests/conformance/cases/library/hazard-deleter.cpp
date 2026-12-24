/* cf-test
purpose = "Move a stateful deleter into a non-leading public base without using overloaded address operators."
clauses = ["saferecl.hp.base", "saferecl.hp.general", "saferecl.hp.holder.mem"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <hazard_pointer>
struct D {
  int *flag = nullptr;
  D() = default;
  explicit D(int *f) : flag(f) {}
  D(const D &) = delete;
  D(D &&) = default;
  D &operator=(D &&) = default;
  template <class T> void operator()(T *p) {
    *flag = p->value;
    delete p;
  }
};
struct Base {
  int other = 9;
};
struct Node : Base, std::hazard_pointer_obj_base<Node, D> {
  int value = 42;
  void operator&() = delete;
};
int main() {
  static int done = 0;
  auto p = new Node;
  auto h = std::make_hazard_pointer();
  h.reset_protection(p);
  p->retire(D(&done));
  return done ? 1 : p->value;
}
