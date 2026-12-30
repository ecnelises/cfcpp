/* cf-test
purpose = "Bind through an earlier extern template declaration and then supply the definition."
clauses = ["temp.explicit"]
mode = "run"
result = 42
*/
template<class T> extern T v;
extern template int v<int>;
template<class T> T v = 42;
template int v<int>;
int main() { return v<int>; }
