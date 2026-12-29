/* cf-test
purpose = "Resolve a finite chain that alternates between two class templates."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
template<int N> struct A;
template<int N> struct B {
  using type = typename A<N - 1>::type;
};
template<int N> struct A {
  using type = typename B<N>::type;
};
template<> struct A<0> {
  using type = int;
};
int main() { return sizeof(A<37>::type) + 38; }
