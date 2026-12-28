/* cf-test
purpose = "Redeclare an imported ordinary type alias for the same type."
clauses = ["module.unit", "basic.link"]
units = ["units/attach_cross_al.cppm"]
mode = "run"
result = 42
*/
import attach_cross_al;
using Alias = int;
int main() { return Alias(42); }
