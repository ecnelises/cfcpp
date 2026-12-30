/* cf-test
purpose = "Extra parentheses around a literal are retained in the initializer."
clauses = ["dcl.ambig.res", "dcl.init"]
mode = "run"
result = 42
*/
template<class T> constexpr int x((42));
int main() { return x<int>; }
