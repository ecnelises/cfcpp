/* cf-test
purpose = "Match the primary through an alias of its containing class."
clauses = ["temp.expl.spec"]
mode = "run"
result = 42
*/
struct S {
  template<class T> static constexpr int n = 1;
};
using A = S;
template<> constexpr int A::n<int> = 42;
int main() { return A::n<int> + A::n<long> - 1; }
