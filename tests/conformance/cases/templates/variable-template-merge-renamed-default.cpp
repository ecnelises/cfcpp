/* cf-test
purpose = "Rebind a dependent default argument to the definition's parameter names."
clauses = ["temp.param"]
mode = "run"
result = 42
*/
template<class T, class U = T> extern U v;
template<class V, class W> W v = 42;
int main() { return v<int>; }
