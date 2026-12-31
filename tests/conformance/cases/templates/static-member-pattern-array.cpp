/* cf-test
purpose = "Deduce the array bound in a member variable pattern."
clauses = ["temp.spec", "temp.deduct.type"]
mode = "run"
result = 42
*/
struct A {
  template<class U> static constexpr int v = 0;
};
template<class T, int N> constexpr int A::v<T[N]> = N;
int main() { return A::v<int[42]>; }
