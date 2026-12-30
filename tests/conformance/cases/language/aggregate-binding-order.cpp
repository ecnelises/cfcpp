/* cf-test
purpose = "Destroy the completed aggregate before its two extended elements, in reverse order."
clauses = ["class.temporary", "basic.start.term"]
mode = "run"
result = 42
hosted = true
stdout = "PBA"
*/
extern "C" int putchar(int);
struct G {
  int tag;
  ~G() { putchar(tag); }
};
struct Pair {
  const G &a;
  const G &b;
  ~Pair() { putchar('P'); }
};
const Pair &p = Pair{{'A'}, {'B'}};
int main() { return p.a.tag == 'A' ? 42 : 1; }
