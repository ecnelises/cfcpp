/* cf-test
purpose = "Reject corresponding templates in two distinct inline namespaces."
clauses = ["class.friend", "dcl.meaning"]
mode = "diagnose"
code = "E.friend.function"
*/
namespace L {
inline namespace I {
template<class T> int f(T);
}
inline namespace J {
template<class T> int f(T);
}
} // namespace L
class X {
  template<class T> friend int L::f(T); // cf-fail
};
int main() { return 42; }
