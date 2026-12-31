/* cf-test
purpose = "Compare a constrained variable specialization with its expanded pointer aliases."
clauses = ["temp.spec.partial.order", "temp.deduct.partial", "temp.constr.order"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.order", "temp.deduct.partial", "temp.constr.order"]
*/
template<class T> using Ptr = T *;
template<class T, class U = Ptr<T>, class V = Ptr<U>>
inline constexpr int result = 0;
template<class T> inline constexpr int result<T, T *, T **> = 1;
template<class T>
  requires(sizeof(T) > 0)
inline constexpr int result<T> = 42;
int main() { return result<int>; }
