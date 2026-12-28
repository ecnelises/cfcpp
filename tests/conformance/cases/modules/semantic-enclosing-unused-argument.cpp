/* cf-test
purpose = "Forwarding an unused concept parameter does not make a named atom concept-dependent."
clauses = ["module.import", "temp.constr.order", "temp.constr.concept"]
years = [26]
units = ["units/semantic_enclosing_unused_argument.cppm"]
mode = "run"
result = 42
*/
import semantic_enclosing_unused_argument;
int main() { return X<A, B>::f(0); }
