/* cf-test
purpose = "Order constrained overloads using the default on the template-template parameter."
clauses = ["module.interface", "module.import", "temp.constr.normal", "temp.constr.atomic"]
units = ["units/semantic_concept_class_head.cppm"]
mode = "run"
result = 42
*/
import semantic_concept_class_head;
static_assert(Via<int> && !Fits<Box<int>>);
int main() { return select(0); }
