/* cf-test
purpose = "A qualified pointer and a pointer to a qualified object are different atomic mappings even if their constraints have the same value."
clauses = ["temp.constr.atomic", "temp.constr.order", "temp.alias", "dcl.type.cv"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T> using Pointer = T *;
template<class T> concept Sized = sizeof(T) != 0;
template<class T> requires Sized<T const *>
int f(T) { return 1; }
template<class T> requires (Sized<const Pointer<T>> && true)
int f(T) { return 2; }
int main() { return f(42); } // cf-fail
