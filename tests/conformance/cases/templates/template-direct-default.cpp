/* cf-test
purpose = "A default function argument is separate from a variable initializer."
clauses = ["dcl.ambig.res", "dcl.fct.default"]
mode = "run"
result = 42
*/
template<class T> constexpr int f(T arg = 42) { return arg; }
int main() { return f<int>(); }
