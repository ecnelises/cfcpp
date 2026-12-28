/* cf-test
purpose = "Forward a class or alias template to a concept and apply its template parameter."
clauses = ["module.interface", "module.import", "temp.constr.normal", "temp.constr.atomic"]
units = ["units/semantic_concept_template_id.cppm"]
mode = "run"
result = 42
*/
import semantic_concept_template_id;
static_assert(Set<int> && !Set<double>);
static_assert(Wrap<Box, float>);
int main() { return rank(0); }
