/* cf-test
purpose = "An ordinary member defined in a named module can read a variable in its provider's unnamed namespace."
clauses = ["basic.link", "dcl.inline", "module.interface"]
mode = "run"
result = 42
units = ["units/expose_member_fn.cppm"]
*/
import expose_member_fn;
int main() { return 6 * Box{}.get(); }
