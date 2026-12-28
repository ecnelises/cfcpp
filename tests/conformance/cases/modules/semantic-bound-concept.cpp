/* cf-test
purpose = "Evaluate a concept with a constant parameter bound to its earlier type parameter."
clauses = ["module.import", "temp.param", "temp.arg.nontype"]
units = ["units/semantic_bound_concept.cppm"]
mode = "run"
result = 42
*/
import semantic_bound_concept;
static_assert(Positive<int, 42> && !Positive<short, -1>);
int main() { return 42; }
