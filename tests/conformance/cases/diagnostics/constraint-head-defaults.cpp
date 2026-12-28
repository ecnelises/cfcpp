/* cf-test
purpose = "An argument template default cannot replace the default of a template template parameter in an atomic mapping."
clauses = ["temp.constr.atomic", "temp.constr.normal", "temp.constr.order", "temp.type", "temp.param"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class X> concept Good = sizeof(X) <= 8;
namespace lib {
template<class T, class U = float> struct Box { U member; };
template<class T, template<class X, class Y = X*> class C = Box>
concept Via = Good<C<T>>;
}
template<class T> requires lib::Via<T>
int select(T) { return 1; }
template<class T> requires (Good<lib::Box<T,float>> && alignof(T) <= 8)
int select(T) { return 42; }
int main() {
  return select(0); // cf-fail
}
