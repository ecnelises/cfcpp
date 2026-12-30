/* cf-test
purpose = "Use one thread-local instance per thread across translation units."
clauses = ["basic.def.odr", "temp.inst", "basic.link", "dcl.stc"]
units = ["units/variable-instantiation-units-tls.cc"]
mode = "run"
result = 42
*/
template<class T> thread_local T v = 17;
int *address();
int main() {
  if (address() != &v<int>)
    return 1;
  *address() += 25;
  return v<int>;
}
