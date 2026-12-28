/* cf-test
purpose = "Read a static member through an alias after forming the dependent pointer type."
clauses = ["module.reach", "temp.dep", "temp.inst"]
units = ["units/semantic_qualified_alias.cppm"]
mode = "run"
result = 42
*/
import semantic_qualified_alias;
static_assert(count<int>() == sizeof(int *));
int main() { return count<double>() == sizeof(double *) ? 42 : 1; }
