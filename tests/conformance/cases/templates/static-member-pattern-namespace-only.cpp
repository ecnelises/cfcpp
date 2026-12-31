/* cf-test
purpose = "Keep qualified specialization of a namespace variable."
clauses = ["temp.spec"]
mode = "run"
result = 42
*/
namespace N {
template<class> constexpr int n = 1;
}
template<class T> constexpr int N::n<T *> = 42;
int main() { return N::n<int *>; }
