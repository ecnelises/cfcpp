/* cf-test
purpose = "Instantiate an out-of-class defaulted copy constructor."
clauses = ["dcl.fct.def.default", "temp.explicit", "class.copy.ctor"]
mode = "run"
result = 42
units = ["units/explicit-default-copy.cc"]
*/
template<class T> struct X {
  int n = 42;
  X() = default;
  X(const X &);
};
extern template struct X<int>;
int main() {
  X<int> x;
  X<int> y(x);
  return y.n;
}
