/* cf-test
purpose = "Two deep instantiations maintain independent active depths."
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
template<int M> struct Other {
  using type = typename Other<M - 1>::type;
};
template<> struct Other<0> {
  using type = char;
};
int main() { return sizeof(Chain<73>::type) + sizeof(Other<78>::type) + 37; }
