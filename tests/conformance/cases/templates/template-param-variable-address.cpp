/* cf-test
purpose = "Use the same address through the template parameter and the template name."
clauses = ["temp.arg.template", "expr.unary.op"]
mode = "run"
result = 42
years = [26]
*/
template <class T> int count = 42;
template <template <class> auto V> int *addr() { return &V<int>; }
int main() { return addr<count>() == &count<int> ? *addr<count>() : 1; }
