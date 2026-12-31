/* cf-test
purpose = "An imported requirement cannot call a private base template."
clauses = ["module.import", "expr.ref", "expr.prim.req"]
mode = "diagnose"
units = ["units/semantic_path_reject_template.cppm"]
code = "E.static_assert"
*/
import semantic_path_reject_template;

struct Base {
private:
  template <class T> int read() { return 42; }
};
struct D : Base {};
static_assert(CanRead<D>); // cf-fail
