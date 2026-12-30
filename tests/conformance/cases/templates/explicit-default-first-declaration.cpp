/* cf-test
purpose = "Retain implicit inline behavior for a constructor defaulted on its first declaration."
clauses = ["temp.explicit", "dcl.fct.def.default"]
mode = "run"
result = 42
units = ["units/explicit-default-inclass.cc"]
*/
template<class T> struct X {
  int n = 42;
  X() = default;
};
extern template struct X<int>;
int main() {
  X<int> x;
  return x.n;
}
