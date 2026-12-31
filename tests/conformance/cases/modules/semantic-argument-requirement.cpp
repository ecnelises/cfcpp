/* cf-test
purpose = "A list-narrowing error makes a dependent call requirement false in the importer."
clauses = ["module.import", "dcl.init.list", "expr.prim.req", "expr.call"]
units = ["units/semantic_argument_requirement.cppm"]
mode = "run"
result = 42
*/
import semantic_argument_requirement;
struct Whole { int operator()(int) const; };
struct Real { int operator()(double) const; };
static_assert(!accepts_list<Whole>());
static_assert(accepts_list<Real>());
int main() { return accepts_list<Real>() ? 42 : 0; }
