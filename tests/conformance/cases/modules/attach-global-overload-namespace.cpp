/* cf-test
purpose = "Redeclare a global function template in a repeated namespace without adding an overload."
clauses = ["module.unit", "basic.link", "temp.over.link"]
units = ["units/attach_global_overload_namespace.cppm"]
mode = "run"
result = 42
*/
import attach_global_overload_namespace;
namespace n {
template<class U> U id(U);
}
int main() { return n::id(42); }
