/* cf-test
purpose = "Invoke an instantiated defaulted move assignment from an xvalue."
clauses = ["dcl.fct.def.default", "temp.explicit", "class.copy.assign"]
mode = "run"
result = 42
units = ["units/explicit-default-moveassign.cc"]
*/
template<class T> struct X {
  int n = 0;
  X &operator=(X &&);
};
extern template struct X<int>;
int main() {
  X<int> x{42}, y{0};
  y = static_cast<X<int> &&>(x);
  return y.n;
}
