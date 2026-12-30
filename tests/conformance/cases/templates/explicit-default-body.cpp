/* cf-test
purpose = "A constructor with a compound statement remains available across units."
clauses = ["temp.explicit", "basic.def.odr"]
mode = "run"
result = 42
units = ["units/explicit-default-ordinary.cc"]
*/
template<class T> struct X {
  int n = 42;
  X();
};
extern template struct X<int>;
int main() {
  X<int> x;
  return x.n;
}
