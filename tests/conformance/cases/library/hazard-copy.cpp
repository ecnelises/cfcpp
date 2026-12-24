/* cf-test
purpose = "Retire an independent copy made while the original object is still protected."
clauses = ["saferecl.hp.general", "saferecl.hp.base", "saferecl.hp.holder.ctor"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <hazard_pointer>
int count;
struct Obj : std::hazard_pointer_obj_base<Obj> {
  int n;
  Obj(int i) : n(i) {}
  ~Obj() { count += n; }
};
int main() {
  auto p = new Obj(21);
  auto h = std::make_hazard_pointer();
  h.reset_protection(p);
  p->retire();
  auto copy = new Obj(*p);
  copy->retire();
  int result = p->n * 2;
  h = {};
  return result;
}
