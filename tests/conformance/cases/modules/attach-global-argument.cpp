/* cf-test
purpose = "Preserve a function parameter default across a global template redeclaration."
clauses = ["module.unit", "basic.link", "temp.over.link"]
units = ["units/attach_global_argument.cppm"]
mode = "run"
result = 42
*/
import attach_global_argument;
template<class T> int f(T, int);
int main() { return f(40); }
