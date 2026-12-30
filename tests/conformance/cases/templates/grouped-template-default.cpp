/* cf-test
purpose = "Use both a default template argument and a default function argument."
clauses = ["dcl.meaning", "dcl.fct.default"]
mode = "run"
result = 42
*/
template<class T = int> T(f)(T a = 42) { return a; }
int main() { return f(); }
