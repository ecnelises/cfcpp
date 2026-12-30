/* cf-test
purpose = "Define a value member of a namespace-qualified specialization outside the namespace."
clauses = ["temp.expl.spec", "namespace.def"]
mode = "run"
result = 42
*/
namespace N {
template<int I> struct A {
  static int n;
};
using X = A<3>;
} // namespace N
template<> int N::X::n = 42;
int main() { return N::X::n; }
