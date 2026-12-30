/* cf-test
purpose = "A deleted copy constructor does not prevent emission of the default constructor."
clauses = ["temp.explicit", "dcl.fct.def.delete"]
mode = "run"
result = 42
units = ["units/explicit-default-deleted.cc"]
*/
template<class T> struct X {
  int n = 42;
  X();
  X(const X &) = delete;
};
extern template struct X<int>;
int main() {
  X<int> x;
  return x.n;
}
