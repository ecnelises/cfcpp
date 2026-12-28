/* cf-test
purpose = "Bind a qualified static member through a template template argument supplied by the importer."
clauses = ["module.reach", "temp.dep", "temp.inst"]
units = ["units/semantic_qualified_ttp.cppm"]
mode = "run"
result = 42
*/
import semantic_qualified_ttp;
template<class T> struct Info {
  static constexpr int n = sizeof(T);
};
int main() { return 38 + count<Info, int>(); }
