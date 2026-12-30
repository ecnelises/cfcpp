/* cf-test
purpose = "Match a pointer to a deduced pointee."
clauses = ["temp.explicit"]
mode = "run"
result = 42
*/
int x = 42;
template<class T> auto *v = &x;
template int *v<int>;
int main() { return *v<int>; }
