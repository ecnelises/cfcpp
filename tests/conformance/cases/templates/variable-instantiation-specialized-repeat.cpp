/* cf-test
purpose = "Ignore repeated instantiation requests for an explicitly specialized object."
clauses = ["temp.expl.spec", "temp.explicit"]
mode = "run"
result = 42
*/
template<class T> T v = 42;
template<> int v<int> = 41;
template int v<int>;
template int v<int>;
int main() { return v<int> + 1; }
