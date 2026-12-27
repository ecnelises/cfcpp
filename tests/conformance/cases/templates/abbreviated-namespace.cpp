/* cf-test
purpose = "A qualified namespace definition can supply a previously declared abbreviated function template."
clauses = ["dcl.fct", "temp.over.link", "namespace.def"]
mode = "run"
result = 42
*/
namespace N { int value(auto n); }
int N::value(auto y) { return y; }
int main() { return N::value(42); }
