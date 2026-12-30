/* cf-test
purpose = "A separate consumer can call a defaulted constructor with only a declaration visible."
clauses = ["temp.explicit", "basic.def.odr"]
mode = "run"
result = 42
units = ["units/explicit-default-direct.cc"]
*/
template<class T> struct X {
  int n = 42;
  X();
};
int main() {
  X<int> x;
  return x.n;
}
