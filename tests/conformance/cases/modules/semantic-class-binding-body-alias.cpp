/* cf-test
purpose = "A later alias of the current class can qualify a call in a method body."
clauses = ["module.import", "class.static.mfct", "basic.lookup.qual"]
units = ["units/semantic_class_binding_body_alias.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_body_alias;
int main() { return X<int>{}.f(); }
