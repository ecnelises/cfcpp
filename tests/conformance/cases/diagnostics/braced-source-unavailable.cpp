/* cf-test
purpose = "Diagnose the absence of a viable candidate during the outer call."
clauses = ["over.best.ics", "over.match.list"]
mode = "diagnose"
code = "E.overload.none"
*/
struct Entry {
  Entry(int, int);
  Entry(const Entry &);
};
void submit(Entry);
int main() { submit({{6, 7}}); } // cf-fail
