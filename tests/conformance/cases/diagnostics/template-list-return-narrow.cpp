/* cf-test
purpose = "Check the destination of a designated return initializer after substituting a non-type template argument."
clauses = ["temp.inst", "stmt.return", "dcl.init.list"]
mode = "diagnose"
code = "E.init.narrowing"
*/
struct Byte {
  unsigned char value;
};
template <int N> Byte make() { return {.value = N}; }
int main() { return make<300>().value; } // cf-fail
