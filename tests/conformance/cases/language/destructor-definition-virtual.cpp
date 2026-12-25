/* cf-test
purpose = "A declared virtual destructor can own a handle to an incomplete type until the out-of-line definition."
clauses = ["class.dtor", "temp.inst", "expr.delete"]
mode = "accept"
*/
template<class T> struct Handle {
  T *p;
  ~Handle() { delete p; }
};
struct Impl;
struct Owner { Handle<Impl> h; virtual ~Owner(); };

int main() {return 42;}
