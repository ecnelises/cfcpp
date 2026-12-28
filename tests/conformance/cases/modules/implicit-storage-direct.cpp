/* cf-test
purpose = "Find global allocation and deallocation by qualified name in a provider that has no header of its own."
clauses = ["basic.stc.dynamic", "module.import"]
units = ["units/implicit_storage_direct.cppm"]
mode = "run"
result = 42
*/
#include <new>
import implicit_storage_direct;
int main() { return run(); }
