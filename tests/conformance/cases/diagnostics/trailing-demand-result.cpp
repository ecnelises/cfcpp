/* cf-test
purpose = "An evaluated call requires completion of the trailing return type"
clauses = ["temp.inst", "dcl.fct"]
mode = "diagnose"
code = "E.lookup.type"
*/
template<class T> struct Product {
  using Result = typename T::missing; // cf-fail
};
struct Empty {};
auto make_product() -> Product<Empty>;
int main() { make_product(); }
