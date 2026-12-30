/* cf-test
purpose = "Look up a header object in nested namespace extensions."
clauses = ["module.reach", "basic.lookup.unqual"]
units = ["units/module_fragment_nested.cppm"]
mode = "run"
result = 42
*/
import module_fragment_nested;
int main() { return api::inner::now(); }
