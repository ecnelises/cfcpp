/* cf-test
purpose = "Combine a qualified static member with the size of a preceding type argument."
clauses = ["module.import", "temp.param"]
units = ["units/semantic_class_scope_default_prior_type.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_default_prior_type;
int main() { return X<char>::f() + X<int>::f<char>() - 41; }
