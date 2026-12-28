/* cf-test
purpose = "Expand empty and nonempty function parameter packs from a declaration in an imported interface."
clauses = ["temp.over.link", "temp.inst", "module.import"]
units = ["units/semantic_fwd_pack.cppm"]
mode = "run"
result = 42
*/
import semantic_fwd_pack;
int run() { return total(19, 23) + total(); }
template<class... U> int total(U... xs) { return (xs + ... + 0); }
int main() { return run(); }
