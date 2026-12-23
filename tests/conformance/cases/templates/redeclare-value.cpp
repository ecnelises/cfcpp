/* cf-test
purpose = "A value argument binding survives a template parameter rename after the call."
clauses = ["temp.over.link","temp.param"]
mode = "run"
result = 42
hosted = false
*/
template <int X> int val();
int main() { return val<42>(); }
template <int N> int val() { return N; }
