/* cf-test
purpose = "Apply dependent defaults from a template-template parameter within sizeof."
clauses = ["module.interface", "module.import", "expr.sizeof"]
units = ["units/semantic_template_size_default.cppm"]
mode = "run"
result = 42
*/
import semantic_template_size_default;
static_assert(Valid<float> && sizeof(Box<float>) == sizeof(short));
int main() { return choose<double>(); }
