/* cf-test
purpose = "Accept a matching pattern with a stronger constraint."
clauses = ["temp.spec", "temp.constr.order"]
mode = "run"
result = 42
*/
struct A {
  template<class U> static constexpr int v = 0;
};
template<class T>
  requires(sizeof(T) == 4)
constexpr int A::v<T> = 42;
int main() { return A::v<char> + A::v<int>; }
