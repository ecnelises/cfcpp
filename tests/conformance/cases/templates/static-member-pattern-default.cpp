/* cf-test
purpose = "Apply a dependent default before matching a same-type partial."
clauses = ["temp.spec"]
mode = "run"
result = 42
*/
struct A {
  template<class U, class V = U> static constexpr int v = 0;
};
template<class T> constexpr int A::v<T, T> = 42;
int main() { return A::v<char> + A::v<int, char>; }
