/* cf-test
purpose = "Preserve an argument pack in an explicit instantiation."
clauses = ["temp.explicit", "temp.variadic"]
mode = "run"
result = 42
*/
template<int... N> int v = (0 + ... + N);
template int v<20, 22>;
int main() { return v<20, 22>; }
