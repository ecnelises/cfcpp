/* cf-test
purpose = "Check parameter attributes before canonicalizing the empty list."
clauses = ["dcl.fct"]
mode = "run"
result = 42
*/
using V = void;
template<class T> int f([[maybe_unused]] V) { return T(42); }
int main() { return f<int>(); }
