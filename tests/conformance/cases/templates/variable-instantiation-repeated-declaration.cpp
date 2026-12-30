/* cf-test
purpose = "Allow repeated extern instantiation declarations before the definition."
clauses = ["temp.explicit"]
mode = "run"
result = 42
*/
template<class T> T v = 42;
extern template int v<int>;
extern template int v<int>;
template int v<int>;
int main() { return v<int>; }
