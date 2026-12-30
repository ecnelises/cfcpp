/* cf-test
purpose = "Define a specialization without any local use."
clauses = ["temp.explicit"]
mode = "run"
result = 42
*/
template<class T> T v = 42;
template int v<int>;
int main() { return 42; }
