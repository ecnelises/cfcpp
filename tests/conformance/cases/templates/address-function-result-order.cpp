/* cf-test
purpose = "The return type participates in partial ordering in an address context."
clauses = ["over.over", "temp.deduct.partial", "temp.func.order"]
mode = "run"
result = 42
*/
int answer = 42;
template<class T> T get() { return nullptr; }
template<class T> T* get() { return &answer; }
int main() { int *(*p)() = &get; return p() == &answer ? 42 : 0; }
