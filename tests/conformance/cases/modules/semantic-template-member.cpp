/* cf-test
purpose = "Distinguish formation of a member type from a size requirement for that type."
clauses = ["module.interface", "module.import", "expr.prim.req.type"]
units = ["units/semantic_template_member.cppm"]
mode = "run"
result = 42
*/
import semantic_template_member;
static_assert(Names<int> && Names<void> && HasSize<int> && !HasSize<void>);
static_assert(width<double>() == sizeof(double));
int main() { return width<short>() + 40; }
