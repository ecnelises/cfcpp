/* cf-test
purpose = "Only the failing specialization of a defined function triggers its assertion."
clauses = ["temp.inst", "dcl.pre"]
mode = "diagnose"
code = "E.static_assert"
*/
template<int N> int read();
int use() { return read<1>() + read<0>(); }
template<int M> int read() {
  static_assert(M > 0); // cf-fail
  return M;
}
