/* cf-test
purpose = "Test an imported destructor requirement against deleted, scalar and class cases."
clauses = ["module.reach", "temp.dep", "expr.prim.id.dtor"]
units = ["units/semantic_dtor_requirement.cppm"]
mode = "run"
result = 42
*/
import semantic_dtor_requirement;
struct A {
  ~A() = delete;
};
struct B {};
static_assert(!CanDestroy<A>);
static_assert(CanDestroy<B>);
static_assert(CanDestroy<int>);
int main() { return 42; }
