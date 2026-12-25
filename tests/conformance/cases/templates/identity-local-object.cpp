/* cf-test
purpose = "Specializations retain the identity of local static address arguments even if the function type has no parameters."
clauses = ["basic.link", "temp.type", "basic.def.odr"]
mode = "run"
result = 42
units = ["units/identity-local-object.cc"]
*/
static int value;
template<int *P> int next() { return ++*P; }
template<int *P> struct State { static int get() { return ++*P; } };
int own() { value = 4; return next<&value>() + State<&value>::get(); }
int peer();
int main() {
  int first = own();
  return first + peer();
}
