/* cf-test
purpose = "Reject mismatched specializations when naming the destructor of an imported class."
clauses = ["module.reach", "temp.dep", "expr.prim.id.dtor"]
units = ["units/semantic_dtor_mismatch.cppm"]
mode = "diagnose"
code = "E.dtor.type"
*/
import semantic_dtor_mismatch;
void stop(Resource<int> *p) {
  p->~Resource<long>(); // cf-fail
}
int main() { return 42; }
