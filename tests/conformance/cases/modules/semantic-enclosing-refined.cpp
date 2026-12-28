/* cf-test
purpose = "A concrete refinement can subsume a disjunction through its common named atom."
clauses = ["module.import", "temp.constr.order", "temp.constr.concept"]
years = [26]
units = ["units/semantic_enclosing_refined.cppm"]
mode = "run"
result = 42
*/
import semantic_enclosing_refined;
int main() { return X<A, B>::f(0); }
