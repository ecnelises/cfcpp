/* cf-test
purpose = "Find the class of a value specialization through a type alias."
clauses = ["temp.spec"]
mode = "run"
result = 42
*/
struct S {
  template<int N, int M> static constexpr int n = 0;
};
using A = S;
template<int I> constexpr int A::n<I, I> = 42;
int main() { return A::n<3, 3> + A::n<3, 2>; }
