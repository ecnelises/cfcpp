/* cf-test
purpose = "Use the primary's zero initialization without adding an initializer to the instantiation."
clauses = ["temp.explicit"]
mode = "run"
result = 42
*/
template<class T> T v;
template int v<int>;
int main() { return v<int> + 42; }
