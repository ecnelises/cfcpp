/* cf-test
purpose = "Resolve the template name in its provider even when the importer declares a different template with the same spelling."
clauses = ["module.reach", "temp.dep", "temp.inst"]
units = ["units/semantic_qualified_shadow.cppm"]
mode = "run"
result = 42
*/
import semantic_qualified_shadow;
namespace provider {
template<class T> struct Data {
  static constexpr int n = 1;
};
} // namespace provider
int main() { return 38 + count<int>(); }
