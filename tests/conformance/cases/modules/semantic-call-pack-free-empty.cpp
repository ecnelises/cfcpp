/* cf-test
purpose = "Keep an empty explicit argument list when the provider has an ordinary overload."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit"]
units = ["units/semantic_call_pack_free_empty.cppm"]
mode = "run"
result = 42
*/
import semantic_call_pack_free_empty;
int main() { return eval(); }
