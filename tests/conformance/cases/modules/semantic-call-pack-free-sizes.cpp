/* cf-test
purpose = "Expand a function parameter pack in a provider function template-id."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit"]
units = ["units/semantic_call_pack_free_sizes.cppm"]
mode = "run"
result = 42
*/
import semantic_call_pack_free_sizes;
int main() { return eval(1, short(), 'a'); }
