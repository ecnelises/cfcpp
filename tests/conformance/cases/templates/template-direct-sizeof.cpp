/* cf-test
purpose = "The size of the bound type participates in a direct initializer."
clauses = ["dcl.ambig.res", "expr.sizeof"]
mode = "run"
result = 42
*/
template<class T> constexpr int size(sizeof(T) + 38);
int main() { return size<int>; }
