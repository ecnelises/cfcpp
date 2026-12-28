/* cf-test
purpose = "Preserve the default template argument of an imported global function template."
clauses = ["module.unit", "basic.link", "temp.param", "temp.over.link"]
units = ["units/attach_global_deduced_default.cppm"]
mode = "run"
result = 42
*/
import attach_global_deduced_default;
template<class U> U f(int n);
int main() { return f<>(42); }
