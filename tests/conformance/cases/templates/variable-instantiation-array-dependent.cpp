/* cf-test
purpose = "Evaluate a bound supplied by a non-type template argument."
clauses = ["temp.explicit"]
mode = "run"
result = 42
*/
template<int N> int v[N] = {42};
template int v<2>[2];
int main() { return v<2>[0]; }
