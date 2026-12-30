/* cf-test
purpose = "A null pointer literal initializes a variable template of pointer type."
clauses = ["dcl.ambig.res", "conv.ptr"]
mode = "run"
result = 42
*/
template<class T> constexpr T *p(nullptr);
int main() { return p<int> ? 0 : 42; }
