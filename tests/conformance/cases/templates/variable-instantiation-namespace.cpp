/* cf-test
purpose = "Instantiate a qualified variable in an enclosing namespace."
clauses = ["temp.explicit"]
mode = "run"
result = 42
*/
namespace N {
template<class T> T v = 42;
}
template int N::v<int>;
int main() { return N::v<int>; }
