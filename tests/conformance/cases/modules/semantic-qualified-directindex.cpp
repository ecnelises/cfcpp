/* cf-test
purpose = "Index the type pack directly in a member qualifier."
clauses = ["module.reach", "temp.dep", "temp.inst", "temp.variadic", "dcl.type.pack.index"]
years = [26]
units = ["units/semantic_qualified_directindex.cppm"]
mode = "run"
result = 42
*/
import semantic_qualified_directindex;
struct X {
  static constexpr int n = 42;
};
int main() { return read<void, X>(); }
