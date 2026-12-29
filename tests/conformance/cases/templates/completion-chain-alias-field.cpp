/* cf-test
purpose = "Alternate between member type lookup and object layout."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
template<int N> struct A;
template<int N> struct B {
  typename A<N - 1>::type value;
};
template<int N> struct A {
  using type = B<N>;
};
template<> struct A<0> {
  using type = int;
};
int main() { return sizeof(B<34>) + 38; }
