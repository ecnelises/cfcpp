/* cf-test
purpose = "Instantiate an out-of-class defaulted copy assignment."
clauses = ["dcl.fct.def.default", "temp.explicit", "class.copy.assign"]
mode = "run"
result = 42
units = ["units/explicit-default-assign.cc"]
*/
template<class T> struct X {
  int n;
  X &operator=(const X &);
};
extern template struct X<int>;
int main() {
  X<int> x{42}, y{0};
  y = x;
  return y.n;
}
