/* cf-test
purpose = "A full constructor specialization is not re-instantiated by its class."
clauses = ["temp.explicit", "temp.expl.spec"]
mode = "run"
result = 42
units = ["units/explicit-default-specialized.cc"]
*/
template<class T> struct X {
  int n = 42;
  X();
};
template<> X<int>::X();
int main() {
  X<int> x;
  return x.n;
}
