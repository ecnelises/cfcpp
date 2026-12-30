/* cf-test
purpose = "Merge inline member variable template instances and preserve writes."
clauses = ["basic.def.odr", "temp.inst", "basic.link"]
units = ["units/variable-instantiation-units-member.cc"]
mode = "run"
result = 42
*/
struct X {
  template<class T> static inline T v = 10;
};
int *address();
int main() {
  if (address() != &X::v<int>)
    return 1;
  *address() += 32;
  return X::v<int>;
}
