/* cf-test
purpose = "Keep same-signature functions in different target namespaces independent."
clauses = ["module.unit", "basic.link"]
units = ["units/attach_cross_samenamed.cppm"]
mode = "run"
result = 42
*/
import attach_cross_samenamed;
namespace local {
int f(int n) { return n; }
} // namespace local
int main() { return local::f(42); }
