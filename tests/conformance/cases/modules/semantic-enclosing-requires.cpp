/* cf-test
purpose = "A requires-expression enclosing a dependent concept-id is a single atomic constraint."
clauses = ["module.import", "temp.constr.order", "temp.constr.concept"]
years = [26]
units = ["units/semantic_enclosing_requires.cppm"]
mode = "run"
result = 42
*/
import semantic_enclosing_requires;
int main() { return X<A, B>::f(0); }
