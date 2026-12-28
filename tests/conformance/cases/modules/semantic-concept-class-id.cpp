/* cf-test
purpose = "Apply a concept to nested dependent class specializations and a pointer to a specialization."
clauses = ["module.interface", "module.import", "temp.constr.normal", "temp.constr.atomic"]
units = ["units/semantic_concept_class_id.cppm"]
mode = "run"
result = 42
*/
import semantic_concept_class_id;
static_assert(Fits<short, 1> && Fits<int, 0>);
static_assert(!Fits<int, 1>);
static_assert(Pointer<int> == (sizeof(void *) == 8));
int main() { return measure(short(3)); }
