/* cf-test
purpose = "Direct initialization admits a dependent static cast."
clauses = ["dcl.ambig.res", "expr.static.cast"]
mode = "run"
result = 42
*/
template<class T> constexpr int value(static_cast<T>(42));
int main() { return value<int>; }
