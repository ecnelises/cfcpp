/* cf-test
purpose = "Diagnose a missing qualified namespace name inside an empty template for expansion"
clauses = ["stmt.expand", "basic.lookup.qual"]
mode = "diagnose"
code = "E.lookup.name"
years = [26]
*/
namespace api {
int present();
}
int main() {
  template for (auto x : {}) {
    api::missing(); // cf-fail
  }
  return 0;
}
