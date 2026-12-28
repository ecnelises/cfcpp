/* cf-test
purpose = "Adjust a local parameter of an imported requirement when the supplied type names an array or function."
clauses = ["expr.prim.req", "module.import", "temp.constr"]
units = ["units/semantic_local_parameter.cppm"]
mode = "run"
result = 42
*/
import semantic_local_parameter;
static_assert(Pointer<int[16]> && Pointer<int()> && !Pointer<int>);
int main() { return 42; }
