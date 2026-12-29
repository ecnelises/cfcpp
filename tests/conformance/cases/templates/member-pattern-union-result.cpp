/* cf-test
purpose = "Normalize the elaborated name of a union result."
clauses = ["temp.over.link"]
mode = "run"
result = 42
*/
union S {
  int n;
};
template<class T> union S f(T);
template<class T> S f(T v) { return {v}; }
int main() { return f(42).n; }
