/* cf-test
purpose = "Follow an extern instantiation declaration with a definition."
clauses = ["temp.explicit"]
mode = "run"
result = 42
*/
template<class T> T v = 42;
extern template int v<int>;
template int v<int>;
int main() { return v<int>; }
