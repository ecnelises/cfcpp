/* cf-test
purpose = "A parenthesized name followed by a value introduces a variable template."
clauses = ["dcl.ambig.res", "dcl.meaning"]
mode = "run"
result = 42
*/
template<class T> constexpr T((v))(42);
int main() { return v<int>; }
