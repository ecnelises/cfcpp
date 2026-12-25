/* cf-test
purpose = "Round-trip inline namespaces and namespace aliases through semantic module interfaces."
clauses = ["module.interface", "namespace.def", "namespace.alias"]
mode = "run"
result = 42
units = ["units/semantic_namespaces.cppm"]
*/
import semantic_namespaces;

int main() {
  if (api::value != 20 || current::value != 20)
    return 1;
  api::Pair p{10, 12};
  return api::compute(p.a + p.b);
}
