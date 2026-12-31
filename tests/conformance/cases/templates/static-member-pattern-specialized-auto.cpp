/* cf-test
purpose = "Deduce the value of a member specialization in an explicit class specialization."
clauses = ["temp.mem"]
mode = "run"
result = 42
*/
template<class X> struct A;
template<> struct A<int> {
  template<class U> static constexpr auto v = 0;
};
template<class U> constexpr auto A<int>::v<U *> = 42L;
int main() { return A<int>::v<int *>; }
