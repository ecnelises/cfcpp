/* cf-test
purpose = "Complete a pending function specialization whose template uses a trailing return type."
clauses = ["temp.over.link", "temp.inst", "module.import"]
units = ["units/semantic_fwd_trailing_type.cppm"]
mode = "run"
result = 42
*/
import semantic_fwd_trailing_type;
int early() { return get(42); }
template<class U> auto get(U n) -> U { return n; }
int main() { return early(); }
