/* cf-test
purpose = "Retain template identity when a defaulted template parameter appears in a size constraint."
clauses = ["module.interface", "module.import", "expr.sizeof"]
units = ["units/semantic_template_size.cppm"]
mode = "run"
result = 42
*/
import semantic_template_size;
int main() { return select(0); }
