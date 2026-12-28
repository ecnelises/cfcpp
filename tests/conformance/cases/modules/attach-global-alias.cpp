/* cf-test
purpose = "Redeclare a global alias template using a different parameter name."
clauses = ["module.unit", "basic.link", "temp.alias"]
units = ["units/attach_global_alias.cppm"]
mode = "run"
result = 42
*/
import attach_global_alias;
template<class U> using A = U;
int main() { return A<int>(42); }
