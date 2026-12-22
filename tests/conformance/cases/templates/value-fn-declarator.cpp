/* cf-test
purpose = "The identifier inside a function pointer declarator binds the parameter"
clauses = ["temp.param","temp.arg.nontype"]
mode = "run"
result = 42
*/
int add(int v) { return v + 1; }
template <int (*F)(int)> int g(int x) { return F(x); }
int main() { return g<add>(41); }
