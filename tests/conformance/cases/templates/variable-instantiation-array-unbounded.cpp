/* cf-test
purpose = "Omit the outer bound on the explicit instantiation."
clauses = ["temp.explicit"]
mode = "run"
result = 42
*/
template<class T> T v[2] = {21, 21};
template int v<int>[];
int main() { return v<int>[1] * 2; }
