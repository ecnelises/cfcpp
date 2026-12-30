/* cf-test
purpose = "Initialize a nontrivial member in the provider translation unit."
clauses = ["temp.explicit", "class.base.init"]
mode = "run"
result = 42
units = ["units/explicit-default-member.cc"]
*/
struct V {
  int n = 42;
  V() {}
};
template<class T> struct X {
  V v;
  X();
};
extern template struct X<int>;
int main() {
  X<int> x;
  return x.v.n;
}
