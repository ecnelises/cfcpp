/* cf-test
purpose = "Instantiate an aggregate class template in an export block."
clauses = ["module.interface", "dcl.pre", "temp.explicit"]
units = ["units/semantic_export_scope_klass.cppm"]
mode = "run"
result = 42
*/
import semantic_export_scope_klass;
int main() { return Pair<int>{40, 2}.a + 2; }
