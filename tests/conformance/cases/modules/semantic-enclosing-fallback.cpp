/* cf-test
purpose = "A constrained declaration ranks above an unconstrained declaration even with a dependent concept."
clauses = ["module.import", "temp.constr.order", "temp.constr.concept"]
years = [26]
units = ["units/semantic_enclosing_fallback.cppm"]
mode = "run"
result = 42
*/
import semantic_enclosing_fallback;
int main() { return X<A, B>::f(0); }
