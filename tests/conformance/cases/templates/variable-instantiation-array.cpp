/* cf-test
purpose = "Instantiate an explicitly bounded array."
clauses = ["temp.explicit"]
mode = "run"
result = 42
*/
template<class T> T v[2] = {20, 22};
template int v<int>[2];
int main() { return v<int>[0] + v<int>[1]; }
