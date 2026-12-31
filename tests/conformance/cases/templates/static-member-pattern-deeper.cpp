/* cf-test
purpose = "Select a member of an ordinary class nested in a class template."
clauses = ["temp.mem"]
mode = "run"
result = 42
*/
template<class X> struct A {
  struct B {
    template<class U> static constexpr int v = 0;
  };
};
template<class X> template<class U> constexpr int A<X>::B::v<U *> = 42;
int main() { return A<int>::B::v<char *> + A<int>::B::v<int>; }
