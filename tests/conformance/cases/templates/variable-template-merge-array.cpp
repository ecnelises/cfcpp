/* cf-test
purpose = "Preserve matching array bounds across declarations."
clauses = ["dcl.array", "temp.decls"]
mode = "run"
result = 42
*/
template<class T> extern T a[2];
template<class U> U a[2] = {20, 22};
int main() { return a<int>[0] + a<int>[1]; }
