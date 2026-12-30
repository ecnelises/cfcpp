/* cf-test
purpose = "Share a partial specialization chosen independently in both units."
clauses = ["basic.def.odr", "temp.inst", "basic.link"]
units = ["units/variable-instantiation-units-partial.cc"]
mode = "run"
result = 42
*/
template<class T> int v = 0;
template<class U> int v<U *> = 10;
int *address();
int main() {
  if (address() != &v<int *>)
    return 1;
  *address() += 32;
  return v<int *>;
}
