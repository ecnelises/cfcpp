/* cf-test
purpose = "Keep a parenthesized constraint on the inner member template head."
clauses = ["temp.mem", "temp.constr.decl"]
mode = "run"
result = 42
*/
template<class X> struct A {
  template<class U> static constexpr int v = 0;
};
template<class X>
template<class T>
  requires(sizeof(T) == 4)
constexpr int A<X>::v<T> = 42;
int main() { return A<int>::v<char> + A<int>::v<int>; }
