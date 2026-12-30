/* cf-test
purpose = "Coalesce independently instantiated writable objects and preserve their address."
clauses = ["basic.def.odr", "temp.inst", "basic.link"]
units = ["units/variable-instantiation-units-shared.cc"]
mode = "run"
result = 42
*/
template<class T> T v = 10;
int *address();
int main() {
  if (address() != &v<int>)
    return 1;
  *address() += 32;
  return v<int>;
}
