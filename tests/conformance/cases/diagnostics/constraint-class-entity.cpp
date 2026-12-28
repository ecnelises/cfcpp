/* cf-test
purpose = "A dependent class template-id in an atomic constraint retains the identity of its primary template."
clauses = ["temp.constr.atomic", "temp.constr.normal", "temp.constr.order", "temp.type"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class X> concept Good = (sizeof(X) == 4);
namespace lib {
template<class, class U = int> struct Box { int data; };
template<class T> concept Via = Good<Box<T>>;
}
namespace other {
template<class X> struct Box { X data; };
template<class T> concept Extra = Good<Box<T>> && alignof(T) <= 8;
}
template<class T> requires lib::Via<T>
int select(T) { return 1; }
template<class T> requires other::Extra<T>
int select(T) { return 42; }
int main() {
  return select(0); // cf-fail
}
