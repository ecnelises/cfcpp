/* cf-test
purpose = "A braced functional conversion in a direct initializer is an expression."
clauses = ["dcl.ambig.res", "expr.type.conv"]
mode = "run"
result = 42
*/
template<class T> constexpr int value(T{42});
int main() { return value<int>; }
