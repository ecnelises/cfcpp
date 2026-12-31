/* cf-test
purpose = "Deduce an array bound after entering the enclosing specialization."
clauses = ["temp.mem"]
mode = "run"
result = 42
*/
template<class X> struct A {
  template<class U> static constexpr int v = 0;
};
template<class X> template<class T, int N> constexpr int A<X>::v<T[N]> = N;
int main() { return A<int>::v<int[42]>; }
