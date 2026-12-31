/* cf-test
purpose = "Keep a default on the member of a specialized class."
clauses = ["temp.mem"]
mode = "run"
result = 42
*/
template<class X> struct A;
template<> struct A<int> {
  template<class U, class V = U> static constexpr int v = 0;
};
template<class T> constexpr int A<int>::v<T, T> = 42;
int main() { return A<int>::v<char> + A<int>::v<int, char>; }
