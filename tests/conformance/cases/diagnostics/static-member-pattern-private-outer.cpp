/* cf-test
purpose = "Forbid external use of a private member after specialization."
clauses = ["temp.mem", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
template<class X> struct A {
private:
  template<class U> static constexpr int v = 0;
};
template<class X> template<class U> constexpr int A<X>::v<U *> = 42;
int main() { return A<int>::v<int *>; } // cf-fail
