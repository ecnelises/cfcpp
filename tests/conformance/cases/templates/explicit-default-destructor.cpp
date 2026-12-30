/* cf-test
purpose = "Execute a member destructor through the provider's defaulted destructor."
clauses = ["dcl.fct.def.default", "temp.explicit", "class.dtor"]
mode = "run"
result = 42
units = ["units/explicit-default-dtor.cc"]
*/
inline int count;
struct V {
  ~V() { count += 42; }
};
template<class T> struct X {
  V v;
  ~X();
};
extern template struct X<int>;
int main() {
  {
    X<int> x;
  }
  return count;
}
