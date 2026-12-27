/* cf-test
purpose = "A template disambiguator inside an empty expansion still looks up a non-dependent namespace name."
clauses = ["stmt.expand", "basic.lookup.qual"]
mode = "diagnose"
code = "E.lookup.name"
years = [26]
*/
namespace api { struct Present {}; }
void f() {
  template for (auto x : {}) {
    using Missing = typename api::template Absent<int>; // cf-fail
  }
}
