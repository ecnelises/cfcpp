/* cf-test
purpose = "Select an array-valued partial specialization with a different bound."
clauses = ["temp.explicit"]
mode = "run"
result = 42
*/
template<class T> int v[1] = {0};
template<class T> int v<T *>[2] = {21, 21};
template int v<int *>[2];
int main() { return v<int *>[1] * 2; }
