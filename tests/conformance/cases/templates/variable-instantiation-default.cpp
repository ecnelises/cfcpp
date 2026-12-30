/* cf-test
purpose = "Bind omitted arguments of an empty template-id."
clauses = ["temp.explicit", "temp.param"]
mode = "run"
result = 42
*/
template<class T = int> T v = 42;
template int v<>;
int main() { return v<int>; }
