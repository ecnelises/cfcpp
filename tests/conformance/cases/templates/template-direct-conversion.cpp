/* cf-test
purpose = "Explore a functional conversion whose operand cannot declare a parameter."
clauses = ["dcl.ambig.res", "expr.type.conv"]
mode = "run"
result = 42
*/
template<class T> constexpr int value(T(42));
int main() { return value<int>; }
