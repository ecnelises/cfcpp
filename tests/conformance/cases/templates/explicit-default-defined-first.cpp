/* cf-test
purpose = "An extern declaration after the constructor definition still permits a later explicit class instantiation."
clauses = ["temp.explicit", "dcl.fct.def.default"]
mode = "run"
result = 42
units = ["units/explicit-default-after.cc"]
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
