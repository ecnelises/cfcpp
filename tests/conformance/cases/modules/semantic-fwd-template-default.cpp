/* cf-test
purpose = "Preserve a default template argument on a call made before the definition."
clauses = ["temp.over.link", "temp.inst", "module.import"]
units = ["units/semantic_fwd_template_default.cppm"]
mode = "run"
result = 42
*/
import semantic_fwd_template_default;
int call() { return value<>(42); }
template<class U> U value(int n) { return U(n); }
int main() { return call(); }
