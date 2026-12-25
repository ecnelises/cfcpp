/* cf-test
purpose = "Permit TU-local uses inside non-inline exported function bodies and local types or usable constants inside inline functions"
clauses = ["basic.link", "module.interface"]
mode = "run"
result = 42
units = ["units/expose_noninline_fn.cppm"]
*/
import expose_noninline_fn;
int main() { return from_noninline() == 32 && from_inline() == 10 ? 42 : 1; }
