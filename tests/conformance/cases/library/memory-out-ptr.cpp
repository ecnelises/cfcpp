/* cf-test
purpose = "Support C++23 std::out_ptr and std::inout_ptr for unique_ptr, shared_ptr with deleter, raw pointers, overwriting existing owners, and null output."
clauses = ["out.ptr"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = {__cpp_lib_out_ptr = 202106}
*/
#include <memory>
#include <version>

static_assert(__cpp_lib_out_ptr >= 202106L);

struct Tracked {
  int value;
  int *deaths;
  Tracked(int v, int *d) : value(v), deaths(d) {}
  ~Tracked() {
    if (deaths)
      ++(*deaths);
  }
};

void create_int(int **out, int val) { *out = new int(val); }

void create_tracked(Tracked **out, int val, int *deaths) {
  *out = new Tracked(val, deaths);
}

void write_null(int **out) { *out = nullptr; }

void replace_int(int **inout, int delta) {
  int old = *inout ? **inout : 0;
  delete *inout;
  *inout = new int(old + delta);
}

void custom_delete(int *p) { delete p; }

int main() {
  std::unique_ptr<int> up;
  create_int(std::out_ptr(up), 10);
  if (!up || *up != 10)
    return 1;
  replace_int(std::inout_ptr(up), 12);
  if (!up || *up != 22)
    return 2;
  write_null(std::out_ptr(up));
  if (up != nullptr)
    return 3;

  int deaths = 0;
  {
    std::unique_ptr<Tracked> tp;
    create_tracked(std::out_ptr(tp), 1, &deaths);
    create_tracked(std::out_ptr(tp), 2, &deaths);
    if (deaths != 1 || !tp || tp->value != 2)
      return 4;
  }
  if (deaths != 2)
    return 5;

  std::shared_ptr<int> sp;
  create_int(std::out_ptr(sp, &custom_delete), 20);
  if (!sp || *sp != 20)
    return 6;

  int *raw = nullptr;
  create_int(std::out_ptr(raw), 22);
  int total = *sp + *raw;
  delete raw;
  return total;
}
