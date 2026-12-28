/* cf-test
purpose = "Check a type requirement without completing its class and reject reference-to-void substitution."
clauses = ["module.interface", "module.import", "expr.prim.req.type"]
units = ["units/semantic_template_requirement.cppm"]
mode = "run"
result = 42
*/
import semantic_template_requirement;
static_assert(Names<Box, int> && Names<Box, void>);
static_assert(Names<Ref, int> && !Names<Ref, void>);
static_assert(Both<int> && !Both<void>);
int main() { return 42; }
