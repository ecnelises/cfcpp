/* cf-test
purpose = "Compose concept mappings through pointer qualification, reference collapsing and a renamed parameter."
clauses = ["temp.constr.atomic", "temp.constr.order", "temp.alias", "dcl.ref", "dcl.type.cv"]
mode = "run"
result = 42
*/
template<class T> using Pointer = T *;
template<class T> using Constant = T const;
template<class T> concept Sized = sizeof(T) != 0;
template<class T> concept Glass = Sized<const T>;
template<class T> concept Reference = Sized<T &&>;
template<class T> requires Sized<T *const>
constexpr int ptr(T) { return 1; }
template<class T> requires (Glass<Pointer<T>> && true)
constexpr int ptr(T) { return 20; }
template<class T> requires Sized<T &>
constexpr int ref(T) { return 1; }
template<class T> requires (Reference<T &> && true)
constexpr int ref(T) { return 22; }
template<class T> requires Sized<T *const>
constexpr int nested(T) { return 1; }
template<class U> requires (Sized<Constant<Pointer<U>>> && true)
constexpr int nested(U) { return 42; }
static_assert(ptr(1) == 20 && ref(1) == 22 && nested(1) == 42);
int main() { return ptr(2) + ref(2); }
