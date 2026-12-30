/* cf-test
purpose = "A literal in parentheses initializes a variable template specialization."
clauses = ["dcl.ambig.res", "dcl.init"]
mode = "run"
result = 42
*/
template<class T> constexpr T value(42);
int main() { return value<int>; }
