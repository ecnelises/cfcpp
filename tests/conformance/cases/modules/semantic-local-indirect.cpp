/* cf-test
purpose = "A local parameter may use more than one pointer layer, and forming a pointer to a reference fails substitution."
clauses = ["expr.prim.req", "module.import", "temp.constr"]
units = ["units/semantic_local_indirect.cppm"]
mode = "run"
result = 42
*/
import semantic_local_indirect;
static_assert(Pointer<int> && !Pointer<int&> && Pointer<void>);
int main() { return 42; }
