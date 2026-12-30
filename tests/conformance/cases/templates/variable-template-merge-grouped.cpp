/* cf-test
purpose = "Parenthesized names can be declared and defined separately."
clauses = ["basic.def.odr", "dcl.meaning"]
mode = "run"
result = 42
*/
template<class T> extern T(v);
template<class U> U(v)(42);
int main() { return v<int>; }
