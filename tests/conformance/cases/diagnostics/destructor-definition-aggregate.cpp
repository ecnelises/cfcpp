/* cf-test
purpose = "Aggregate initialization potentially invokes every class element destructor, including that of a named union variant."
clauses = ["class.dtor", "dcl.init.aggr"]
mode = "diagnose"
code = "E.dtor.deleted"
*/
struct Part { ~Part() = delete; };
union Data {
  int n;
  Part part;
  ~Data() {}
};
int main() {
  Data d{42}; // cf-fail
  return d.n;
}
