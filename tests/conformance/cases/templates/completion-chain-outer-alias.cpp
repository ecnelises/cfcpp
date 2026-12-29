/* cf-test
purpose = "Look through a free alias to a recursively defined member type."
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
template<int N> using X = typename Chain<N>::type;
int main() { return sizeof(X<61>) + 38; }
