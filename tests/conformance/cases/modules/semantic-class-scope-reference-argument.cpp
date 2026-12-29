/* cf-test
purpose = "Match a reference parameter to the globally qualified current specialization."
clauses = ["module.import", "temp.local"]
units = ["units/semantic_class_scope_reference_argument.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_reference_argument;
int main() { return X<int>{}.f(X<int>{}); }
