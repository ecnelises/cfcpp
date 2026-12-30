/* cf-test
purpose = "Preserve constant initialization from the primary template."
clauses = ["temp.explicit", "dcl.constinit"]
mode = "run"
result = 42
*/
template<class T> constinit T v = 42;
template int v<int>;
int main() { return v<int>; }
