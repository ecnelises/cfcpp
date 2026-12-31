/* cf-test
purpose = "Turn an invalid qualified requirement into a false constraint."
clauses = ["module.import", "expr.ref", "expr.prim.req"]
mode = "run"
result = 42
units = ["units/semantic_path_requirement.cppm"]
*/
import semantic_path_requirement;

struct A {
  enum Kind { value = 42 };
  using Tag = Kind;
};
struct B {};
class Hidden {
  enum Tag { value = 1 };
};
static_assert(HasValue<A>);
static_assert(!HasValue<B>);
static_assert(!HasValue<Hidden>);
int main() { return HasValue<A> ? 42 : 0; }
