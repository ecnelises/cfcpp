/* cf-test
purpose = "Define the instantiation within its own namespace."
clauses = ["temp.explicit"]
mode = "run"
result = 42
*/
namespace N {
template<class T> T v = 42;
template int v<int>;
} // namespace N
int main() { return N::v<int>; }
