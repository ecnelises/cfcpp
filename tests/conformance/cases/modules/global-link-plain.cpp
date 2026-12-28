/* cf-test
purpose = "Call a global namespace function defined with C++ language linkage in a named module."
clauses = ["module.unit", "dcl.link", "basic.link"]
units = ["units/global_link_plain.cppm"]
mode = "run"
result = 42
*/
int answer(int);
int main() { return answer(40); }
