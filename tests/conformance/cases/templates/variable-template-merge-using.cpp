/* cf-test
purpose = "An earlier using-declaration keeps the completed template entity."
clauses = ["temp.inst", "namespace.udecl"]
mode = "run"
result = 42
*/
namespace N {
template<class T> extern T v;
}
using N::v;
namespace N {
template<class U> U v = 42;
}
int main() { return v<int>; }
