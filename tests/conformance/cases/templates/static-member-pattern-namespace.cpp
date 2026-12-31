/* cf-test
purpose = "Match the primary through a namespace-qualified class name."
clauses = ["temp.spec", "temp.mem"]
mode = "run"
result = 42
*/
namespace N {
struct A {
  template<class T> static constexpr int n = 1;
};
} // namespace N
template<class T> constexpr int N::A::n<T *> = 42;
int main() { return N::A::n<int *> + N::A::n<int> - 1; }
