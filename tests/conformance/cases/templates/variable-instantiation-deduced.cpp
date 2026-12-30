/* cf-test
purpose = "Redeclare a deduced specialization with its concrete object type."
clauses = ["temp.explicit"]
mode = "run"
result = 42
*/
template<class T> auto v = T(42);
template int v<int>;
int main() { return v<int>; }
