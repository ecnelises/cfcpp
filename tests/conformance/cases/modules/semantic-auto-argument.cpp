/* cf-test
purpose = "Read two deduced integral arguments from imported specializations."
clauses = ["module.import", "temp.arg.nontype", "temp.type"]
units = ["units/semantic_auto_argument.cppm"]
mode = "run"
result = 42
*/
import semantic_auto_argument;
int main() { return A::value + B::value; }
