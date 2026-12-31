/* cf-test
purpose = "An enum outside the object hierarchy cannot qualify the imported member access."
clauses = ["module.import", "expr.ref", "expr.prim.req"]
mode = "diagnose"
units = ["units/semantic_path_reject_foreign.cppm"]
code = "E.static_assert"
*/
import semantic_path_reject_foreign;

enum Tag { value = 42 };
struct D {};
static_assert(HasValue<D>); // cf-fail
