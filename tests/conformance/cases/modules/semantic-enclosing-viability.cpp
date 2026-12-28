/* cf-test
purpose = "Satisfaction uses the actual class arguments to discard an unsatisfied candidate."
clauses = ["module.import", "temp.constr.order", "temp.constr.concept"]
years = [26]
units = ["units/semantic_enclosing_viability.cppm"]
mode = "run"
result = 42
*/
import semantic_enclosing_viability;
int main() { return X<Never, A>::f(0); }
