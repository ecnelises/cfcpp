/* cf-test
purpose = "Use a concept parameter and a qualified concept argument in compound requirements after import."
clauses = ["module.interface", "temp.arg.template", "expr.prim.req.compound", "temp.constr.concept", "temp.constr.atomic"]
mode = "run"
years = [26]
result = 42
units = ["units/semantic_concept_result.cppm"]
*/
import semantic_concept_result;
template<class T> concept Local = sizeof(T) > 4;
struct Small { int read() const { return 42; } };
struct Large { double read() const { return 1; } };
static_assert(Check<Small, api::Four> && !Check<Large, api::Four>);
static_assert(!Check<int, Local> && Check<Large, Local>);
static_assert(Forward<Large, Local> && !Forward<Small, Local>);
static_assert(Narrow<Small> && !Narrow<Large> && !Narrow<int>);
int main() { return Small{}.read(); }
