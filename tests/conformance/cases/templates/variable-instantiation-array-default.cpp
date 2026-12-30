/* cf-test
purpose = "Apply a default template argument before the array suffix."
clauses = ["temp.explicit"]
mode = "run"
result = 42
*/
template<class T = int> T v[1] = {42};
template int v<>[1];
int main() { return v<int>[0]; }
