/* cf-test
purpose = "CWG 2815 counts loss of noexcept on a reference parameter when comparing direct, overloaded and user-defined initializers."
clauses = ["over.ics.ref", "over.ics.rank", "over.over", "conv.fctptr"]
years = [26]
mode = "run"
result = 42
*/
using Plain = int(int);
using Safe = int(int) noexcept;
int read(int n) noexcept { return n; }
long read(long n) { return n; }
int fetch(int n) noexcept { return n; }
int choose(Plain &) { return 0; }
int choose(Safe &) { return 14; }
int compare(Plain &) { return 0; }
int compare(Safe *) { return 14; }
struct View {
  operator Safe &() const { return fetch; }
};
int main() {
  if (choose(fetch) != 14)
    return 1;
  return choose(read) + choose(View{}) + compare(fetch);
}
