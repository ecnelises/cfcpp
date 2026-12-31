/* cf-test
purpose = "Fill a default argument before matching a repeated parameter."
clauses = ["temp.mem"]
mode = "run"
result = 42
*/
template<class X> struct A {
  template<class U, class V = U> static constexpr int v = 0;
};
template<class X> template<class T> constexpr int A<X>::v<T, T> = 42;
int main() { return A<int>::v<char> + A<int>::v<int, char>; }
