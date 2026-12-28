/* cf-test
purpose = "Keep a local namespace enumeration distinct from an imported enumeration."
clauses = ["module.unit", "basic.link"]
units = ["units/attach_cross_enumx.cppm"]
mode = "run"
result = 42
*/
import attach_cross_enumx;
namespace local {
enum class E;
enum class E { a = 42 };
} // namespace local
int main() { return int(local::E::a); }
