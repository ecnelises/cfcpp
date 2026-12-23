/* cf-test
purpose = "Merge declarations involving explicit and deduced forwarding arguments."
clauses = ["temp.over.link","temp.param"]
mode = "run"
result = 42
hosted = false
*/
template <class R, class... T> R sum(T &&...v);
template <class A, class... B> A sum(B &&...vals) { return (vals + ...); }
int main() { return sum<int>(40, 2); }
