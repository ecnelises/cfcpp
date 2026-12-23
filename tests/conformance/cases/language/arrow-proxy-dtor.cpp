/* cf-test
purpose = "Select overloaded arrow before explicit destruction of an active member"
clauses = ["over.ref","class.dtor"]
mode = "run"
result = 42
hosted = false
*/
int destroyed = 0;
struct A {
  ~A() { ++destroyed; }
};
struct P {
  A *p;
  A *operator->() const { return p; }
};
union U {
  A a;
  U() : a() {}
  ~U() {}
};
int main() {
  U u;
  P p{&u.a};
  p->~A();
  return destroyed == 1 ? 42 : 0;
}
