/* cf-test
purpose = "Find names in a global fragment inline namespace from its parent extension."
clauses = ["module.reach", "namespace.def", "basic.lookup.unqual"]
units = ["units/module_fragment_inline.cppm"]
mode = "run"
result = 42
*/
import module_fragment_inline;
int main() { return api::now(); }
