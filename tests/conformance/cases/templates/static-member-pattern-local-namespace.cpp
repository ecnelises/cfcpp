/* cf-test
purpose = "Specialize in the primary class's namespace."
clauses = ["temp.spec"]
mode = "run"
result = 42
*/
namespace N {
struct A {
  template<int N, int M> static constexpr int n = 0;
};
template<int I> constexpr int A::n<I, I> = 42;
} // namespace N
int main() { return N::A::n<3, 3> + N::A::n<3, 2>; }
