/* cf-test
purpose = "Keep a pending specialization of a nullary function template with a constant template argument."
clauses = ["temp.over.link", "temp.inst", "module.import"]
units = ["units/semantic_fwd_value.cppm"]
mode = "run"
result = 42
*/
import semantic_fwd_value;
int early() { return get<42>(); }
template<int M> int get() { return M; }
int main() { return early(); }
