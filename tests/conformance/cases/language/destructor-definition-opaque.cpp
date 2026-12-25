/* cf-test
purpose = "Deleting an owner can refer to its out-of-line destructor without instantiating its member definitions here."
clauses = ["class.dtor", "temp.inst", "expr.delete"]
mode = "accept"
*/
template<class T> struct Handle {
  T *p;
  ~Handle() { delete p; }
};
struct Impl;
struct Owner { Handle<Impl> h; ~Owner(); };
void use(Owner *p) { delete p; }
int main() {return 42;}
