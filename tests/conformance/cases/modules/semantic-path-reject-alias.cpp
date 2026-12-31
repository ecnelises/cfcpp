/* cf-test
purpose = "A private alias cannot qualify a member access in an imported requirement."
clauses = ["module.import", "expr.ref", "expr.prim.req"]
mode = "diagnose"
units = ["units/semantic_path_reject_alias.cppm"]
code = "E.static_assert"
*/
import semantic_path_reject_alias;

struct Base {
  enum Kind { value = 42 };

private:
  using Tag = Kind;
};
struct D : Base {};
static_assert(HasValue<D>); // cf-fail
