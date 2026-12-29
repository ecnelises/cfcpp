/* cf-test
purpose = "Complete nested member classes in a terminating specialization chain."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
template<int N> struct Chain {
  struct Inner {
    using type = typename Chain<N - 1>::Inner::type;
  };
};
template<> struct Chain<0> {
  struct Inner {
    using type = int;
  };
};
int main() { return sizeof(Chain<32>::Inner::type) + 38; }
