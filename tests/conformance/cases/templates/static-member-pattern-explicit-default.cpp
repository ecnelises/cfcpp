/* cf-test
purpose = "Complete an empty argument list with the primary's default."
clauses = ["temp.expl.spec"]
mode = "run"
result = 42
*/
struct A {
  template<class T = int> static constexpr int n = 0;
};
template<> constexpr int A::n<> = 42;
int main() { return A::n<>; }
