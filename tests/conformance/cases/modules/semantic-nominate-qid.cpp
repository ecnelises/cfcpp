/* cf-test
purpose = "Find a qualified explicit template-id in a secondary nominated namespace."
clauses = ["module.reach", "namespace.udir", "namespace.qual"]
units = ["units/semantic_nominate_qid.cppm"]
mode = "run"
result = 42
*/
import semantic_nominate_qid;

int main() { return run(1); }
