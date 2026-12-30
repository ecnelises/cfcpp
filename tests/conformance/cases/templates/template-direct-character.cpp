/* cf-test
purpose = "A character literal can be converted to the template argument type."
clauses = ["dcl.ambig.res", "lex.ccon"]
mode = "run"
result = 42
*/
template<class T> constexpr T n('*');
int main() { return n<int>; }
