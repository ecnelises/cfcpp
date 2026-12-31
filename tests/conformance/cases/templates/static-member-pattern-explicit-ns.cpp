/* cf-test
purpose = "Define a full specialization outside the class's namespace."
clauses = ["temp.expl.spec"]
mode = "run"
result = 42
*/
namespace N {
struct A {
  template<class T> static constexpr int n = 1;
};
} // namespace N
template<> constexpr int N::A::n<int> = 42;
int main() { return N::A::n<int> + N::A::n<long> - 1; }
