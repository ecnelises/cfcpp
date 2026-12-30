/* cf-test
purpose = "Define a namespace variable template with a qualified name."
clauses = ["class.static.data", "namespace.def"]
mode = "run"
result = 42
*/
namespace N {
template<class T> extern T v;
}
template<class T> T N::v = 42;
int main() { return N::v<int>; }
