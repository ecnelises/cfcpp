/* cf-test
purpose = "Compare a specialization with nested dependent defaults through an alias to its fully written template-id."
clauses = ["temp.constr.atomic", "temp.constr.normal", "temp.constr.order", "temp.type", "temp.alias"]
mode = "run"
result = 42
*/
template<class X> concept Good = (sizeof(X) > 0);
namespace lib {
template<class T, class U = T*, class V = U**> struct Box {};
template<class T> using Alias = Box<T>;
template<class T> concept Via = Good<Alias<T>>;
}
namespace api = lib;
template<class T> requires lib::Via<T>
int select(T) { return 1; }
template<class T> requires (Good<api::Box<T, T*, T***>> && sizeof(T) > 0)
int select(T) { return 42; }
int main() { return select(0); }
