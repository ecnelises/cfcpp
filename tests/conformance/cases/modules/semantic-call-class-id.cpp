/* cf-test
purpose = "Instantiate an imported call with explicit alias and pointer template arguments."
clauses = ["module.interface", "module.import", "temp.arg.explicit"]
units = ["units/semantic_call_class_id.cppm"]
mode = "run"
result = 42
*/
import semantic_call_class_id;
static_assert(size<int>() == sizeof(int) + sizeof(void *));
static_assert(size<double>() == sizeof(double) + sizeof(void *));
int main() { return int(size<short>() - sizeof(void *)) + 40; }
