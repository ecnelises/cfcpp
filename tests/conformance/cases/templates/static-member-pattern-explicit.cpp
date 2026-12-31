/* cf-test
purpose = "Select exactly the specialized argument type."
clauses = ["temp.expl.spec"]
mode = "run"
result = 42
*/
struct A {
  template<class T> static constexpr int n = 1;
};
template<> constexpr int A::n<int> = 42;
int main() { return A::n<int> + A::n<long> - 1; }
