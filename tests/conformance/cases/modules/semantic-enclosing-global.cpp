/* cf-test
purpose = "A leading scope resolution operator selects namespace concepts hidden by the class parameters."
clauses = ["module.import", "temp.constr.order", "temp.constr.concept"]
years = [26]
units = ["units/semantic_enclosing_global.cppm"]
mode = "run"
result = 42
*/
import semantic_enclosing_global;
int main() { return X<A, B>::f(0); }
