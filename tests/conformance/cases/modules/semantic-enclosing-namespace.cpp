/* cf-test
purpose = "Qualified concepts participate in ordinary refinement even if the last identifier is a parameter name."
clauses = ["module.import", "temp.constr.order", "temp.constr.concept"]
years = [26]
units = ["units/semantic_enclosing_namespace.cppm"]
mode = "run"
result = 42
*/
import semantic_enclosing_namespace;
int main() { return X<A, B>::f(0); }
