/* cf-test
purpose = "The instantiated constructor and accessor share the same private member layout."
clauses = ["temp.explicit", "class.access"]
mode = "run"
result = 42
units = ["units/explicit-default-private.cc"]
*/
template<class T> class X {
  int n = 42;

public:
  X();
  int get() const { return n; }
};
extern template class X<int>;
int main() {
  X<int> x;
  return x.get();
}
