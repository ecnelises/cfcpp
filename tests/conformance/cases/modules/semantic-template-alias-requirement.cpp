/* cf-test
purpose = "Substitute a dependent alias member in a type requirement before evaluating a later constraint."
clauses = ["module.interface", "module.import", "expr.prim.req.type"]
units = ["units/semantic_template_alias_requirement.cppm"]
mode = "run"
result = 42
*/
import semantic_template_alias_requirement;
struct Element { using type = short; };
static_assert(Two<Element> && !Two<int>);
static_assert(!Valid<int> && Valid<Element>);
int main() { return 40 + size<Element>(); }
