/* cf-test
purpose = "An unused explicit specialization is still a definition requiring semantic analysis"
clauses = ["temp.expl.spec", "temp.inst"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int get(T);
template<> int get<int>(int x) {
  return absent; // cf-fail
}
