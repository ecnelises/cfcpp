/* cf-test
purpose = "Recover actual integral argument types of concrete dependent specializations after import."
clauses = ["module.import", "temp.param", "temp.arg.nontype"]
units = ["units/semantic_bound_argument.cppm"]
mode = "run"
result = 42
*/
import semantic_bound_argument;
int main() { return A::value + B::value; }
