/* cf-test
purpose = "Qualified lookup follows the using directives visible at the template definition"
clauses = ["temp.res", "namespace.qual"]
mode = "run"
result = 42
*/
namespace Early {
int pick(long) { return 42; }
}
namespace Late {
int pick(int) { return 0; }
}
namespace N {
using namespace Early;
}
template <class T> int run(T x) { return N::pick(x); }
namespace N {
using namespace Late;
}
int main() { return run(1) + N::pick(1); }
