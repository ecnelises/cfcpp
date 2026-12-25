/* cf-test
purpose = "Defining the owning destructor instantiates a member destructor which deletes an incomplete object."
clauses = ["class.dtor", "temp.inst", "expr.delete"]
mode = "accept"
[cxx26]
mode = "diagnose"
code = "E.delete.incomplete"
*/
template<class T> struct Handle {
  T *p;
  ~Handle() { delete p; } // cf-fail
};
struct Impl;
struct Owner { Handle<Impl> h; ~Owner() {} };

int main() {return 42;}
