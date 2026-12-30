/* cf-test
purpose = "Invoke an instantiated defaulted move constructor from an xvalue."
clauses = ["dcl.fct.def.default", "temp.explicit", "class.copy.ctor"]
mode = "run"
result = 42
units = ["units/explicit-default-move.cc"]
*/
template<class T> struct X {
  int n = 42;
  X() = default;
  X(X &&);
};
extern template struct X<int>;
int main() {
  X<int> x;
  X<int> y(static_cast<X<int> &&>(x));
  return y.n;
}
