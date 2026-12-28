/* cf-test
purpose = "Convert a constant in a dependent application in an imported alias template."
clauses = ["module.import", "temp.param", "temp.arg.nontype"]
units = ["units/semantic_value_application.cppm"]
mode = "run"
result = 42
*/
import semantic_value_application;
int main() { return Answer<short>::value; }
