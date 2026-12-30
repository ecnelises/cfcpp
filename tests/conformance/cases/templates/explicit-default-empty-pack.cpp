/* cf-test
purpose = "Retain an empty trailing pack across independently compiled constructor calls."
clauses = ["temp.explicit", "temp.variadic"]
mode = "run"
result = 42
units = ["units/explicit-default-packed.cc"]
*/
template<class T, class... Args> struct X {
  int n = 42;
  X();
};
extern template struct X<int>;
int main() {
  X<int> x;
  return x.n;
}
