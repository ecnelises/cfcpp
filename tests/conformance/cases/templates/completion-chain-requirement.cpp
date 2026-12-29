/* cf-test
purpose = "A type requirement can demand a sequence of specializations."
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
template<class T>
concept Has = requires { typename T::type; };
int main() { return Has<Chain<64>> ? 42 : 1; }
