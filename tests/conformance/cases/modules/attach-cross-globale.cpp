/* cf-test
purpose = "Complete a global-module enum from a linkage declaration in a named interface."
clauses = ["module.unit", "basic.link"]
units = ["units/attach_cross_globale.cppm"]
mode = "run"
result = 42
*/
import attach_cross_globale;
enum class E { a = 42 };
int main() { return int(E::a); }
