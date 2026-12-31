/* cf-test
purpose = "Deduce equal non-type arguments in an ordinary nested class."
clauses = ["temp.spec"]
mode = "run"
result = 42
*/
struct O {
  struct A {
    template<int N, int M> static constexpr int n = 0;
  };
};
template<int I> constexpr int O::A::n<I, I> = 42;
int main() { return O::A::n<3, 3> + O::A::n<3, 2>; }
