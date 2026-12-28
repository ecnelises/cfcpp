/* cf-test
purpose = "Apply defaults from the parameter head before the differently defaulted argument template when normalizing a concept-id."
clauses = ["temp.constr.atomic", "temp.constr.normal", "temp.constr.order", "temp.type", "temp.param"]
mode = "run"
result = 42
*/
template<class X> concept Good = sizeof(X) > 0;
namespace lib {
template<class T, class U = float> struct Box { U member; };
template<class T, template<class X, class Y = X*> class C = Box>
concept Via = Good<C<T>>;
}
template<class T> requires lib::Via<T>
int select(T) { return 1; }
template<class T> requires (Good<lib::Box<T,T*>> && sizeof(T) > 0)
int select(T) { return 42; }
template<class T, template<class X, class Y = T**> class C = lib::Box>
concept Other = Good<C<T>>;
template<class T> requires Other<T>
int check(T) { return 2; }
template<class T> requires (Good<lib::Box<T, T**>> && sizeof(T) > 0)
int check(T) { return 42; }
int main() { return check(0.0) == 42 ? select(0) : 3; }
