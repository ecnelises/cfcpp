/* cf-test
purpose = "Match a constrained member of a fully specialized class."
clauses = ["temp.mem"]
mode = "run"
result = 42
*/
template<class X> struct A;
template<> struct A<int> {
  template<class U> static constexpr int v = 0;
};
template<class T>
  requires(sizeof(T) == 4)
constexpr int A<int>::v<T> = 42;
int main() { return A<int>::v<char> + A<int>::v<int>; }
