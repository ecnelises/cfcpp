/* cf-test
purpose = "Substitute an array bound in the nested member pattern."
clauses = ["temp.mem"]
mode = "run"
result = 42
*/
template<class X> struct A {
  struct B {
    template<class U> static constexpr int v = 0;
  };
};
template<class X> template<class T, int N> constexpr int A<X>::B::v<T[N]> = N;
int main() { return A<int>::B::v<int[42]>; }
