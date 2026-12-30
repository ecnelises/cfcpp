/* cf-test
purpose = "Explicitly instantiate a nested non-template class of a specialization."
clauses = ["temp.explicit", "temp.mem"]
mode = "run"
result = 42
units = ["units/explicit-default-nested.cc"]
*/
template<class T> struct O {
  struct X {
    int n = 42;
    X();
  };
};
extern template struct O<int>::X;
int main() {
  O<int>::X x;
  return x.n;
}
