/* cf-test
purpose = "Omit an unsatisfied member even when explicitly instantiating its class."
clauses = ["temp.explicit", "temp.constr.decl"]
mode = "run"
result = 42
units = ["units/explicit-default-constrained.cc"]
*/
template<class T> struct X {
  int n = 42;
  X();
  T invalid()
    requires(sizeof(T) == 0)
  {
    return T::bad;
  }
};
extern template struct X<int>;
int main() {
  X<int> x;
  return x.n;
}
