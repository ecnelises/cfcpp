/* cf-test
purpose = "Extern objects, static data members, incomplete classes, and unknown-bound arrays can be referenced by address or non-reading constant operations."
clauses = ["expr.const"]
years = [20, 23, 26]
mode = "run"
result = 42
*/
struct S {
  int x;
  constexpr int m() const { return 7; }
};
struct C {
  static int x;
};
struct Inc;

extern int g;
extern S gs;
extern int a;
extern int b;
extern Inc inc;
extern int arr[];

constexpr int f(int &r) { return sizeof(r) ? 42 : 0; }
constexpr int test(S &s) { return s.m(); }
constexpr int *get_g() { return &g; }
constexpr int *get_x() { return &C::x; }
constexpr Inc *get_inc() { return &inc; }
constexpr int *get_arr() { return arr; }

static_assert(f(g) == 42);
static_assert(test(gs) == 7);
static_assert(&a != &b);
static_assert(get_g() == &g);
constexpr int *pg = get_g();
constexpr int *px = get_x();
constexpr Inc *pi = get_inc();
constexpr int *pa = get_arr();

struct Inc {
  int v;
};

int g = 1;
S gs{2};
int a = 3;
int b = 4;
int C::x = 5;
Inc inc{6};
int arr[3] = {10, 20, 30};

int main() {
  if (pg != &g || px != &C::x || pi != &inc || pa != arr)
    return 1;
  return f(g);
}
