/* cf-test
purpose = "Define a constructor between extern template and the explicit class instantiation."
clauses = ["temp.explicit", "dcl.fct.def.default", "basic.def.odr"]
mode = "run"
result = 42
units = ["units/explicit-default-late.cc"]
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
