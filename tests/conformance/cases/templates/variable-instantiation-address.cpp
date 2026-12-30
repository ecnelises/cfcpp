/* cf-test
purpose = "Keep an existing address valid through an extern declaration and a definition."
clauses = ["temp.explicit"]
mode = "run"
result = 42
*/
template<class T> T v = 42;
int *p = &v<int>;
extern template int v<int>;
template int v<int>;
int main() { return *p; }
