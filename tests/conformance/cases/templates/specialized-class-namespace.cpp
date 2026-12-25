/* cf-test
purpose = "A qualified specialization and its ordinary member definition can appear in an enclosing namespace."
clauses = ["temp.expl.spec", "class.mfct"]
mode = "run"
result = 42
*/
namespace impl { template<class T> struct Reader; }
template<> struct impl::Reader<int> { int f(int); };
int impl::Reader<int>::f(int n) { return n; }
int main() { return impl::Reader<int>{}.f(42); }
