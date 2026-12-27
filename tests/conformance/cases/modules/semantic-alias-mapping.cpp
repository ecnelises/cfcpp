/* cf-test
purpose = "Use alias template defaults and concept type and value defaults from an imported declaration in the ordering of local overloads."
clauses = ["module.interface", "temp.alias", "temp.constr.atomic", "temp.constr.order", "temp.param"]
mode = "run"
result = 42
units = ["units/semantic_alias_mapping.cppm"]
*/
import semantic_alias_mapping;
template<class T> requires Sized<T, T *>
constexpr int pick(T) { return 1; }
template<class T> requires (Sized<T> && Large<T>)
constexpr int pick(T) { return 20; }
template<class T> requires Large<T, 4>
constexpr int own(T) { return 1; }
template<class U> requires (Large<U> && Sized<U, Forward<U>>)
constexpr int own(U) { return 22; }
template<class T> requires Sized<T, Forward<T>>
constexpr int through(T) { return 1; }
template<class U> requires (Sized<U, Ptr<U>> && Large<U>)
constexpr int through(U) { return 42; }
static_assert(pick(1) == 20 && pick('c') == 1);
static_assert(own(1) == 22 && through(1) == 42);
int main() { return pick(1) + own(1); }
