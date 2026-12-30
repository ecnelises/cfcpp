/* cf-test
purpose = "Substitute an integral argument into the initializer."
clauses = ["temp.explicit"]
mode = "run"
result = 42
*/
template<int N> int v = N + 2;
template int v<40>;
int main() { return v<40>; }
