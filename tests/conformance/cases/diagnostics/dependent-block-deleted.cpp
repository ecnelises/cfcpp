/* cf-test
purpose = "Default initialization of a dependent local object must select a usable constructor."
clauses = ["dcl.init", "temp.inst"]
mode = "diagnose"
code = "E.overload.deleted"
*/
template<class T> int create() {
  T item; // cf-fail
  return 42;
}
struct Closed { Closed() = delete; };
int main() { return create<Closed>(); }
