/* cf-test
purpose = "Run the dynamic initializer of a shared specialization exactly once."
clauses = ["basic.def.odr", "temp.inst", "basic.link"]
units = ["units/variable-instantiation-units-init.cc"]
mode = "run"
result = 42
*/
extern int n;
int seed();
template<class T> int v = seed();
int read();
int main() {
  if (read() != v<int>)
    return 1;
  return read() + n;
}
