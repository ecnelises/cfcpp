/* cf-test
purpose = "Allow an explicit definition for an internal linkage template."
clauses = ["temp.explicit"]
mode = "run"
result = 42
*/
template<class T> static int v = 42;
template int v<int>;
int main() { return v<int>; }
