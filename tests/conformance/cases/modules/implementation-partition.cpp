/* cf-test
purpose = "An implementation partition supplies a function used in the primary interface"
clauses = ["module.import","module.unit"]
mode = "run"
result = 42
units = ["units/internal.cppm","units/detail.cppm"]
*/
import detail;
int main() { return answer(); }
