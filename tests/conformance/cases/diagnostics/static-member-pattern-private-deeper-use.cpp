/* cf-test
purpose = "Reject access through the qualified name of a nested class."
clauses = ["temp.mem", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
template<class X> struct A {
  struct B {
  private:
    template<class U> static constexpr int v = 0;
  };
};
template<class X> template<class U> constexpr int A<X>::B::v<U *> = 42;
int main() { return A<int>::B::v<int *>; } // cf-fail
