/* cf-test
purpose = "An unused explicit instantiation declaration does not require a template definition."
clauses = ["temp.explicit"]
mode = "run"
result = 42
*/
template<class T> extern T v;
extern template int v<int>;
int main() { return 42; }
