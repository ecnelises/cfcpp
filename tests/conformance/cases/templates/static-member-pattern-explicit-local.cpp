/* cf-test
purpose = "Define the specialization in the namespace of the enclosing class."
clauses = ["temp.expl.spec"]
mode = "run"
result = 42
*/
namespace N {
struct A {
  template<class T> static constexpr int n = 1;
};
template<> constexpr int A::n<int> = 42;
} // namespace N
int main() { return N::A::n<int> + N::A::n<long> - 1; }
