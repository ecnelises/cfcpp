/* cf-test
purpose = "Exclude ordinary free overloads after an explicit empty argument list."
clauses = ["module.reach", "temp.names", "temp.dep"]
units = ["units/semantic_memberid_freeempty.cppm"]
mode = "run"
result = 42
*/
import semantic_memberid_freeempty;
int main() { return eval(42); }
