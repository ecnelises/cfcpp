/* cf-test
purpose = "A dependent arithmetic expression can initialize a variable template."
clauses = ["dcl.ambig.res", "temp.param"]
mode = "run"
result = 42
*/
template<int N> constexpr int v(N + 2);
int main() { return v<40>; }
