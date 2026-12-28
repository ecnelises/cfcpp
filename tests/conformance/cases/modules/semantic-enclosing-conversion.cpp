/* cf-test
purpose = "Refinement can order viable conversion functions that ignore both concept parameters."
clauses = ["module.import", "temp.constr.order", "temp.constr.concept"]
years = [26]
units = ["units/semantic_enclosing_conversion.cppm"]
mode = "run"
result = 42
*/
import semantic_enclosing_conversion;
int main() { return X<A, B>{}; }
