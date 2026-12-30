/* cf-test
purpose = "Instantiate a defaulted equality operator declared separately."
clauses = ["dcl.fct.def.default", "temp.explicit", "class.eq"]
mode = "run"
result = 42
units = ["units/explicit-default-compare.cc"]
*/
template<class T> struct X {
  int n;
  bool operator==(const X &) const;
};
extern template struct X<int>;
int main() {
  X<int> x{42}, y{42};
  return x == y ? x.n : 1;
}
