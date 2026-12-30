/* cf-test
purpose = "Preserve the specialized variable across both forms of explicit instantiation."
clauses = ["temp.expl.spec", "temp.explicit"]
mode = "run"
result = 42
*/
template<class T> T v = {};
template<> int v<int> = 42;
extern template int v<int>;
template int v<int>;
int main() { return v<int>; }
