/* cf-test
purpose = "Merge global function template declarations with renamed packs."
clauses = ["module.unit", "basic.link", "temp.over.link"]
units = ["units/attach_global_pack.cppm"]
mode = "run"
result = 42
*/
import attach_global_pack;
template<class... U> int count(U...);
int main() { return count(19, 23); }
