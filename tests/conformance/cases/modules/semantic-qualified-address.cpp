/* cf-test
purpose = "Take the address of a dependent static member and dereference the ordinary pointer."
clauses = ["module.reach", "temp.dep", "temp.inst"]
units = ["units/semantic_qualified_address.cppm"]
mode = "run"
result = 42
*/
import semantic_qualified_address;
int main() { return *pointer<42>(); }
