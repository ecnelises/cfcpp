/* cf-test
purpose = "Instantiate the destructor required by a used default argument."
clauses = ["temp.inst", "dcl.fct.default", "class.dtor"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct Handle {
  Handle(T *) {}
  ~Handle() { T::cleanup(); } // cf-fail
};
struct Forward;
int run(Handle<Forward> = nullptr);
int main() { return run(); }
