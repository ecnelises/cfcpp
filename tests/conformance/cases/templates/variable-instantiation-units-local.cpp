/* cf-test
purpose = "Keep a namespace static variable template local to each translation unit."
clauses = ["basic.def.odr", "temp.inst", "basic.link"]
units = ["units/variable-instantiation-units-local.cc"]
mode = "run"
result = 42
*/
template<class T> static T v = 15;
int *address();
int main() {
  if (address() == &v<int>)
    return 1;
  *address() += 12;
  return *address() + v<int>;
}
