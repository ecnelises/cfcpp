/* cf-test
purpose = "Suppress only the requested argument list."
clauses = ["temp.explicit"]
mode = "run"
result = 42
*/
template<class T> T v = 42;
extern template int v<int>;
int main() { return v<long>; }
