/* cf-test
purpose = "A binder may store every argument for a nullary call"
clauses = ["func.bind.partial","func.require"]
mode = "run"
result = 42
hosted = true
[cxx20]
clauses = ["func.bind.front","func.require"]
*/
#include <functional>
int add(int x, int y) { return x + y; }
int main() { return std::bind_front(add, 40, 2)(); }
