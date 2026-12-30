/* cf-test
purpose = "Emit the base initialization from the out-of-class default definition."
clauses = ["temp.explicit", "class.base.init"]
mode = "run"
result = 42
units = ["units/explicit-default-base.cc"]
*/
struct A {
  int n;
  A() : n(42) {}
};
template<class T> struct X : A {
  X();
};
extern template struct X<int>;
int main() {
  X<int> x;
  return x.n;
}
