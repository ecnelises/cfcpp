/* cf-test
purpose = "A later declaration can add a default after the definition."
clauses = ["temp.param"]
mode = "run"
result = 42
*/
template<class T> int v = 42;
template<class U = int> extern int v;
int main() { return v<>; }
