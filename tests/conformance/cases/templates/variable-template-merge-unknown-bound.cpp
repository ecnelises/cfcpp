/* cf-test
purpose = "Complete an omitted array bound in the definition."
clauses = ["dcl.array", "temp.decls"]
mode = "run"
result = 42
*/
template<class T> extern T a[];
template<class U> U a[2] = {20, 22};
int main() { return a<int>[0] + a<int>[1]; }
