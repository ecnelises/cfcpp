/* cf-test
purpose = "Preserve the inner dimension of a multidimensional array."
clauses = ["temp.explicit"]
mode = "run"
result = 42
*/
template<class T> T v[2][1] = {{20}, {22}};
template int v<int>[][1];
int main() { return v<int>[0][0] + v<int>[1][0]; }
