/* cf-test
purpose = "A bound qualified by an alias of the enclosing class survives a second alias."
clauses = ["module.import", "dcl.typedef", "temp.local", "dcl.array"]
units = ["units/semantic_class_binding_self_alias.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_self_alias;
int main() { return X<int>::m + 26; }
