/* cf-test
purpose = "Another class template can request the final nested type."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
template<int N> struct Chain {
  using type = typename Chain<N - 1>::type;
};
template<> struct Chain<0> {
  using type = int;
};
template<int I> struct More {
  using type = typename Chain<I>::type;
};
int main() { return sizeof(More<61>::type) + 38; }
