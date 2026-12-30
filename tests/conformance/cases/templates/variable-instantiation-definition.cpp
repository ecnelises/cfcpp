/* cf-test
purpose = "Name a variable template in an explicit instantiation definition."
clauses = ["temp.explicit"]
mode = "run"
result = 42
*/
template<class T> T v = 42;
template int v<int>;
int main() { return v<int>; }
