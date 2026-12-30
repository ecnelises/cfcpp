/* cf-test
purpose = "A dependent return type precedes the parenthesized name."
clauses = ["dcl.meaning", "temp.fct"]
mode = "run"
result = 42
*/
template<class T> T(f)(T v) { return v; }
int main() { return (f)(42); }
