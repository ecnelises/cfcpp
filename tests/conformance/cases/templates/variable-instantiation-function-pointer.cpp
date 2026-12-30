/* cf-test
purpose = "Retain the function signature of a pointer variable template."
clauses = ["temp.explicit"]
mode = "run"
result = 42
*/
int f(int i) { return i + 2; }
template<class T> T (*v)(T) = f;
template int (*v<int>)(int);
int main() { return v<int>(40); }
