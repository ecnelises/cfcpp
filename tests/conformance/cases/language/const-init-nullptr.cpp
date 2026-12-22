/* cf-test
purpose = "C++26 admits const default-initialization of nullptr_t and obtains a null value on conversion"
clauses = ["dcl.init","conv.lval"]
mode = "diagnose"
[cxx20]
code = "E.init.const"
[cxx23]
code = "E.init.const"
[cxx26]
mode = "run"
result = 42
*/
int main() {
  const decltype(nullptr) n; // cf-fail
  int *p = n;
  return p == nullptr ? 42 : 0;
}
