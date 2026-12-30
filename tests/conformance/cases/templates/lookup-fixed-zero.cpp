/* cf-test
purpose = "An actual integer literal zero still binds to a pointer after template argument substitution."
clauses = ["temp.dep.candidate", "conv.ptr"]
mode = "run"
result = 42
*/
template<class T> constexpr bool valid(T *ptr) { return ptr == nullptr; }
static_assert(valid<int>(0));
int main() { return 42; }
