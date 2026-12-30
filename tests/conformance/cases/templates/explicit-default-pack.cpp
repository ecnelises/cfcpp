/* cf-test
purpose = "Use a nonempty argument pack in a default member initializer."
clauses = ["temp.explicit", "temp.variadic"]
mode = "run"
result = 42
units = ["units/explicit-default-packmany.cc"]
*/
template<class T, class... Args> struct X {
  int n = 40 + sizeof...(Args);
  X();
};
extern template struct X<int, char, long>;
int main() {
  X<int, char, long> x;
  return x.n;
}
