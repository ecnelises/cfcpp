/* cf-test
purpose = "An eligible atom subsumes a disjunction that shares it with a concept-dependent constraint."
clauses = ["module.import", "temp.constr.order", "temp.constr.concept"]
years = [26]
units = ["units/semantic_enclosing_disjunction.cppm"]
mode = "run"
result = 42
*/
import semantic_enclosing_disjunction;
int main() { return X<A, B>::f(0); }
