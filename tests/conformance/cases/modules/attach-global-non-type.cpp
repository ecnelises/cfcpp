/* cf-test
purpose = "Merge a global function template after renaming a non-type parameter."
clauses = ["module.unit", "basic.link", "temp.over.link"]
units = ["units/attach_global_non_type.cppm"]
mode = "run"
result = 42
*/
import attach_global_non_type;
template<int M> int val();
int main() { return val<42>(); }
