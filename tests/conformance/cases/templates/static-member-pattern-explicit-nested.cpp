/* cf-test
purpose = "Resolve a full specialization under two class qualifiers."
clauses = ["temp.expl.spec"]
mode = "run"
result = 42
*/
struct O {
  struct A {
    template<class T> static constexpr int n = 1;
  };
};
template<> constexpr int O::A::n<int> = 42;
int main() { return O::A::n<int> + O::A::n<long> - 1; }
