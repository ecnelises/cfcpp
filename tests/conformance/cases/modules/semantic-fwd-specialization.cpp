/* cf-test
purpose = "Keep an explicit specialization when the importer completes the primary afterwards."
clauses = ["temp.over.link", "temp.inst", "module.import"]
units = ["units/semantic_fwd_specialization.cppm"]
mode = "run"
result = 42
*/
import semantic_fwd_specialization;
template<> int f<int>(int n) { return n + 2; }
template<class U> int f(U n) { return int(n); }
int main() { return f(40); }
