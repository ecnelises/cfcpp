/* cf-test
purpose = "Expand explicit type arguments on a function found only in the provider."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit"]
units = ["units/semantic_call_pack_free.cppm"]
mode = "run"
result = 42
*/
import semantic_call_pack_free;
int main() { return eval(1, 2, 'a'); }
