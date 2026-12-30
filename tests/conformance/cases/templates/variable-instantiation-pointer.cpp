/* cf-test
purpose = "Preserve the pointer type of an instantiation."
clauses = ["temp.explicit"]
mode = "run"
result = 42
*/
int n = 42;
template<class T> T *v = &n;
template int *v<int>;
int main() { return *v<int>; }
