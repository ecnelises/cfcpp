/* cf-test
purpose = "Apply the inner constraint inside a nested class."
clauses = ["temp.mem", "temp.constr.decl"]
mode = "run"
result = 42
*/
template<class X> struct A {
  struct B {
    template<class U> static constexpr int v = 0;
  };
};
template<class X>
template<class T>
  requires(sizeof(T) == 4)
constexpr int A<X>::B::v<T> = 42;
int main() { return A<int>::B::v<char> + A<int>::B::v<int>; }
