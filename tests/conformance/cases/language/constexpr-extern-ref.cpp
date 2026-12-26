/* cf-test
purpose = "P2280 allows unknown global references inside constant evaluations without reading their values or exporting their addresses."
clauses = ["expr.const"]
years = [23, 26]
mode = "run"
result = 42
*/
extern int &r;
extern int (&arr)[];

constexpr int accept(int &) { return 42; }
constexpr int call_r() { return accept(r); }
constexpr int *addr_r() { return &r; }
constexpr int accept_arr(int *p) { return p ? 42 : 0; }

static_assert(call_r() == 42);
static_assert(addr_r() == addr_r());
static_assert(accept_arr(arr) == 42);

int backing = 1;
int &r = backing;
int backing_arr[2] = {10, 20};
int (&arr)[] = backing_arr;

int local_backing = 2;
int &lr = local_backing;
constexpr int call_lr() { return accept(lr); }
static_assert(call_lr() == 42);

int main() { return call_r() == 42 && call_lr() == 42 ? 42 : 1; }
