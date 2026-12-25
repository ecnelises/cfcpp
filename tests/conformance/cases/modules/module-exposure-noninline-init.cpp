/* cf-test
purpose = "Permit a non-inline exported variable initializer in a module interface to read a TU-local variable"
clauses = ["basic.link", "module.interface"]
mode = "run"
result = 42
units = ["units/expose_noninline.cppm"]
*/
import expose_noninline;
int main() { return value; }
